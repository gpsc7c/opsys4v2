#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>
#include <iostream>
#include <string>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/msg.h>
#include <sys/queue.h>
#include <errno.h>
#include "msgbuffer.h"
#include "PCBstruct.h"
#include "PSQstruct.h"
#include "increment.h"
#include "textOut.h"
#define SHMKEY 779988 //common key
#define BUFFSZ (sizeof(int) * 2)
#ifndef second
#define second 1000000000
#define NSinMS 1000000
#endif
#define QUANTUM 250000
#define ALL 100
#define BLOCK 5
#define TERM 0
//create table and ques
struct PCB processTable[20];
struct PSQ readyQ[20];
struct PSQ blockQ[20];
//handle the alarm
void signalHandler(int sig){
	if(sig == SIGINT){
		fprintf(stderr, "Signal Handler: Interrupt signal sent.\n");
	}
	else{
		fprintf(stderr, "Signal Handler:\n"
			" Too much time passed before all workers returned.\n");
	}
	int shmid = shmget(SHMKEY, BUFFSZ, 0777);
	if(shmid == -1){
		fprintf(stderr, "ERROR: signalHandler:\n"
				" Error in shmget. "
				"shared memory must be deleted separately\n");
	}
	//attach the pointer to the shared block
	int * oint = (int*)(shmat(shmid, 0, 0));
	if(oint <= 0){
		fprintf(stderr, "ERROR: signalHandler:\n"
				" Error, shm attach failed, "
				"shared memory must be deleted separately\n");
	}
	shmdt(oint);//detach from shared memory pointer
	shmctl(shmid, IPC_RMID, NULL);//free shared memory
	for(int i = 0; i < 20; i++){
		if(processTable[i].pid !=0){
			kill(processTable[i].pid, SIGKILL);
		}
	}
	exit(1);
}
//typical arg handler
std::string* argHandler(int argc, char** argv){
	signal(SIGINT, signalHandler);	//signal handler for 
						//interrupt (ctrl-c)
	signal(SIGALRM, signalHandler);//signal handler for 60 sec alarm
	if(argc > 7){
		fprintf(stderr, "Too many arguments\n");
		help();
		return NULL;
	}
	int option;
	//REMEMBER TO CHANGE BASE CASES BACK
	std::string baseCase[] = {"1", "1", "10000", "logfile.txt"};
	int maxCustomArgs = 4;
	std::string* args = new std::string [maxCustomArgs];
	for(int i = 0; i < 4; i++){
		args[i] = baseCase[i];
	}
	while((option = getopt(argc, argv, "hn:s:t:i:f:")) != -1){
		switch(option){
			case 'h':
				help();
				return NULL;
				break;
			case 'n':
				args[0] = optarg;
				break;
			case 's':
				args[1] = optarg;
				break;
			case 't':
				args[2] = optarg;
				break;
			case 'f':
				args[3] = optarg;
				break;
			default:
				fprintf(stderr, "ERROR: oss.cpp: argHandler:\n"
						"Incorrect invocation.\nPlease"
						" view the help manual\n");
				help();
				return NULL;
				break;
		}
	}
	return args;
}

int main(int argc, char** argv){
	std::string* args;
	args = argHandler(argc, argv);
	if(args == NULL){
		return 0;
	}
	//convert args data to usable ints before it is used in forks and user
	int childNum = std::stoi(args[0]);	//total number of children
	int childMax = std::stoi(args[1]);	//child maximum at a time
	if(childMax > 20 && childNum > 18){
		fprintf(stderr, "ERROR:oss.cpp:main:\n"
				"Attempting to run too many processes\n"
				"The table holds a maximum of 20, and"
				" needs space to manouevre them.\n");
		exit(1);
	}
	//child spawning interval
	int intervalN = (std::stoi(args[2]));

	std::string logName = args[3];//name of logfile
	int unlaunched = childNum;  //counter for processes yet to be launched
	int currentLaunched = -1;   //tracks  current active programs
	int stat, prevSec, prevNano;//tracking variables for previous 
				    //information and status
	//declarations for variables used in loops
	FILE *logfile = fopen(logName.c_str(), "wa");
	if(logfile == NULL){
		perror("ERROR:oss.cpp:main\n Error opening file");
		return 1;
	}
	///////////////msg buffer setup//////////////
	msgbuffer buf1;
	int msqid;
	key_t key;
	system("touch msgq.txt");

	//get a key for the msg queue
	if ((key = ftok("msgq.txt", 1)) == -1){
		perror("ERROR:oss.cpp:main:\n ftok\n");
		fclose(logfile);
		exit(1);
	}
	//message queue setup
	if ((msqid = msgget(key, PERMS | IPC_CREAT)) == -1){
		perror("ERROR:oss.cpp:main:\n msgget error\n");
		fclose(logfile);
		exit(1);
	}
	//declaration of variables necessary for the working part of the
	//process and executing the workers.
	pid_t childPid, termPid;
	childPid = termPid = 1;
	char progName[] = "./worker";
	//gets the shared memory block
	int shmid = shmget(SHMKEY, BUFFSZ, 0777 | IPC_CREAT);
	if(shmid == -1){
		fprintf(stderr, "ERROR: oss.cpp: main:\n"
				" Error in shmget.\n");
		fclose(logfile);
		return 1;
	}
	//attach the pointer to the shared block
	int * oint = (int*)(shmat(shmid, 0, 0));
	if(oint <= 0){
		fprintf(stderr, "ERROR: oss.cpp: main:\n"
				" Error, shm attach failed\n");
		fclose(logfile);
		shmctl(shmid, IPC_RMID, NULL);//free shared memory	
		return 1;
	}
	//seconds and nanoseconds
	oint[0] = oint[1] = prevSec = prevNano = 0;
	
	alarm(60);
	
	//set seed
	srand(time(NULL));
	int msgTracker = 0;	//iterator for keeping track of who to send
				//msgs to
	int isTerm = 0;		//boolean as int to hold check if we need to 
				//wait and handle on a child's termination.
	while(unlaunched > 0 || currentLaunched != 0){
		if(unlaunched == childNum){
			currentLaunched = 0;
		}
		
		if(oint[1] == 500000000 || oint[1] == 0){
			PCBOut(logfile, processTable);
		}
		//checks for space in table and amount of time passed 
		//being sufficient
		int emptyTable = PCBCheck(processTable);
		int ivlGood = intervalCheck(oint[0], oint[1], 
				prevSec, prevNano, 0, intervalN);
		//check to see if we're below max concurrent workers, 
		//we still need to launch more and either the table 
		//is empty or enough time has passed
		if((currentLaunched < childMax && unlaunched > 0) 
				&& (ivlGood || emptyTable)){
			//ANY OSS NECESSARY RANDOM NUMS GO HERE FOR NOW
			//arguments for forked process
	////////////////////////////////////////////////////////////////////////
	//NOTE THAT ivlGood IS A PLACEHOLDER WHILE WE DETERMINE	(WHETHER/HOW  //
	//MANY OF) THESE FUNCTION CALLS ARE NECESSARY OR NOT. DO NOT UNCOMMENT//
	//& DO NOT RUN SERIOUS TESTS IF ivlGood IS IN THE FOLLOWING FUNCTIONS //
	////////////////////////////////////////////////////////////////////////
			char* uArgs[] = 
			{progName}; 
			childPid = fork(); //Child splits from parent here
			//on success exec, on fail error
			if(childPid == 0){
				//being called w/ placeholder for now
				execl(uArgs[0],uArgs[0], NULL);
			}
			if(childPid == -1){
				fprintf(stderr, "ERROR: oss.cpp: main:\n"
						" Failed to fork.\n");
			}
			//entry into PCB behavior
			int i = 0;	
			//check until unoccupied
			while(processTable[i].occupied && i != 20){
				++i;
			}
			PCBCreate(&processTable[i], childPid, oint[0], oint[1]);
			//set time for interval
			prevSec = oint[0];	
			prevNano = oint[1];

			//increments counters
			++currentLaunched;
			--unlaunched;
		}
		
		//check if anyone is in the system
		if(currentLaunched != 0){
			//find whomever is in the system
			/////////////////////////////////
			//SCHEDULER
			/*
			**
			//scheduler(processTable, blockQ, readyQ, oint);
			**
			*/
			//SCHEDULER
			/////////////////////////////////
			/*if(wasBlocked){
				incrementClock(oint, true);
				dequeue(processTable[msgTracker], blockQ);
			}
			if(!wasBlocked){incrementClock(oint, false);}*/
			//send a message to whomever is in the system
			buf1.mtype = processTable[msgTracker].pid;
			buf1.pidTermData = processTable[msgTracker].pid;
			//writing output for send
			outLogSnd(logfile, msgTracker, 
					processTable[msgTracker].pid,
					oint[0], oint[1]);

			buf1.timeData = QUANTUM;		
			if (msgsnd(msqid, &buf1, 
				sizeof(msgbuffer)-sizeof(long), 0) == -1) {
				printf("Error sending message to child\n");
				exit(2);
			}
			//receive answer as to child time usage
			if(msgrcv(msqid, &buf1, sizeof(msgbuffer), getpid(), 0)
					==-1){		
				perror("ERROR: oss.cpp: main:\n "
						"Error receiving msg");
				exit(1);
			}
			//writing output for receive
			outLogRcv(logfile, msgTracker, 
					processTable[msgTracker].pid,
					oint[0], oint[1]);
			if(buf1.timeData < 0){
				isTerm = 1;
				termPid = processTable[msgTracker].pid;
			}
			
			//EDIT PCB HERE

			msgTracker++;
		}

		//if child has finished
		if(isTerm){
			waitpid(-1, &stat, WNOHANG);
			//makes sure it's not lost
			//clear the entry and decrement
			PCBDelete(&processTable[msgTracker - 1]);
			currentLaunched--;
			isTerm = 0;
		}
		incrementClock(oint, false);
	}
	//once all remaining children finish
	if(msgctl(msqid, IPC_RMID, NULL) == -1){
		perror("ERROR: oss.cpp: main:\n "
			"msgctl to get rid of queue in parent failed.\n");
		exit(2);
	}
	shmdt(oint);//detach from shared memory pointer
	shmctl(shmid, IPC_RMID, NULL);//free shared memory
	fclose(logfile);
	return 0;
}
