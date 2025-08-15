#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/msg.h>
#include <errno.h>
#include <cstdlib>
#include <cstdio>
#include "msgbuffer.h"
#include "PCBstruct.h"
#define SHMKEY 779988 //common key
#define BUFFSZ (sizeof(int) * 2)
#ifndef SECOND
#define second 1000000000
#endif
#define QUANTUM 2500
#define ALL 100
#define BLOCK 1
#define TERM -1
int judgeProb(int pid){
	int prob = 0;
	srand(pid);
	prob = rand()%100;
	if(prob > BLOCK){
		return  ALL;
	}
	if(prob > TERM){
		return BLOCK;
	}
	return TERM;
}
int main(int argc, char** argv) {
	//setup for time to live and pids
	//int timeQuantum = std::stoi(argv[1]);
	pid_t worker, oss;
	oss = getppid();
	worker = getpid();
	//msgqueue setup
	msgbuffer buf;
	buf.mtype = 1;
	int msqid = 0;
	key_t key;
	//get a key for the msg queue
	if ((key = ftok("msgq.txt", 1)) == -1){
		perror("ERROR:worker.cpp:main:\n ftok error\n");
		exit(1);
	}
	//message queue setup
	if ((msqid = msgget(key, PERMS)) == -1){
		perror("ERROR:worker.cpp:main:\n msgget error\n");
		exit(1);
	}
	//get shared memory block
	int shmid = shmget(SHMKEY, BUFFSZ, 0777);
	if(shmid == -1){
		fprintf(stderr, "ERROR: worker.cpp: main:\n"
				" Error in shmget.\n");
	}
	//attach to shared memory
	int * wint = (int*)(shmat(shmid, 0, 0));
	if(wint <= 0){
		fprintf(stderr, "ERROR: worker.cpp: main:\n"
				" Error, shm attach failed");
	}
	//take actions
	fprintf(stdout, "Worker PID:%d PPID:%d SysClockS: %d SysClockNano: "
			"%d--Just starting\n", worker, oss, wint[0], wint[1]);
	int i = 1;
	bool done = false;
	int status = 7;//placeholder number, not intended for use
	int TTR = -1;  //Time to run (this time)
	int TTRUsed = 0;//how much TTR was used if blocked
	//while the clock is still going, gain permission to check, then
	while(!done){
		//msgQ usage
		if(msgrcv(msqid, &buf, sizeof(msgbuffer), getpid(), 0) == -1){
			perror("ERROR:worker.cpp:main:\n "
					"failed to receive msg from oss.");
			exit(1);
		}
		//set time to be utilized
		TTR = buf.timeData;
		//checks to see whether we are continuing, 
		status = judgeProb(worker);
		if(status == BLOCK || status == TERM){
			TTRUsed = (rand() % (TTR - 1)) + 1;
			buf.timeData = TTRUsed * status;
		}
		buf.pidTermData = status;
		if(msgsnd(msqid,&buf,sizeof(msgbuffer)-sizeof(long), 0) 
				== -1){
			perror("ERROR:worker.cpp:main:\n "
				"failed to send msg to oss.");
			exit(1);
		}
		if(status == TERM){
			exit(0);
		}
		i++;
	}
	exit(1);
}
