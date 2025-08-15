#include <unistd.h>
#include <stdio.h>
#ifndef second
#define second 1000000000
#endif
struct PCB {
	int occupied;	//either true or false
	pid_t pid;		//process id of this child
	int startSec;	//time when it was forked in seconds
	int startNano;	//time when it was forked in nanoseconds
	int serviceSec;	//time it has been serviced
	int serviceNano;
	int eventWaitSec; //time it will become unblocked
	int eventWaitNano;
	int timeAtWaitSec; //time it was when it was blocked
	int timeAtWaitNano;
	double ratio;		//Service Time / runtime
	int blocked;		//flag as to whether ps is blocked or not
};

//outputs the PCB table
void PCBOut(FILE* logfile, PCB* processTable){
	int totalRows = 20;
	fprintf(stdout, "|%-6s||%-7s||%-10s||%-7s||%-10s||%-6s||%-10s||%-6s|\n",
			 "Entry", "Occupy", "PID", "StartS", "StartN", "ServS", "ServN","Ratio");
	fprintf(logfile, "|%-6s||%-7s||%-10s||%-7s||%-10s||%-6s||%-10s||%-6s|\n",
			 "Entry", "Occupy", "PID", "StartS", "StartN", "ServS", "ServN","Ratio");
	for(int i = 0; i < totalRows; i++){
		fprintf(stdout, "|%-6d||%-7d||%-10d||%-7d||%-10d||%-6d||%-10d||%-6f|\n", 
				i, processTable[i].occupied,
				processTable[i].pid, 
				processTable[i].startSec,
				processTable[i].startNano,
				processTable[i].serviceSec,
				processTable[i].serviceNano,
				processTable[i].ratio);
		fprintf(logfile, "|%-6d||%-7d||%-10d||%-7d||%-10d||%-6d||%-10d||%-6f|\n", 
				i, processTable[i].occupied,
				processTable[i].pid, 
				processTable[i].startSec,
				processTable[i].startNano,
				processTable[i].serviceSec,
				processTable[i].serviceNano,
				processTable[i].ratio);
	}
}
//Edits the PCB entry for each process (in and out)
void PCBCreate(PCB *entry, pid_t pid, int sec, int nano){
	entry->occupied = 1;
	entry->pid = pid;
	entry->startSec = sec;
	entry->startNano = nano;
	entry->serviceSec = 0;
	entry->serviceNano = 0;
	entry->eventWaitSec = 0;
	entry->eventWaitNano = 0;
	entry->blocked = 0;
}
//updates the PCB table for service time
void PCBEdit(PCB *entry, int servN, int sec, int nano, int block){
	//updates the amount of time the ps has been in the system
	entry->serviceNano += servN;
	if(entry->serviceNano >= second){
		entry->serviceSec += 1;
		entry->serviceNano -= second;
	}
}
//PCBBlock sets values for a to-be waiting blocked program
void PCBBlock(PCB *entry, int eventS, int eventN, int sec, int nano, int block){
	entry->blocked = block;
	if(block){
		entry->eventWaitSec = eventS;
		entry->eventWaitNano = eventN;
		entry->timeAtWaitSec = sec;
		entry->timeAtWaitNano = nano;
	}
	if(!block){
		entry->eventWaitSec = entry->eventWaitNano 
		= entry->timeAtWaitSec = entry->timeAtWaitNano = 0;
	}
}
//creates a ratio based on time serviced by system / time in system
void PCBUpdate(PCB *entry, int sec, int nano){
	double totalServ = (entry->serviceSec * second + entry->serviceNano);
	double start = (entry->startSec * second + entry->startNano);
	double current = (sec * second + nano);
	double ratio = (totalServ / (current - start));
	entry->ratio = ratio;
}
void PCBDelete(PCB *entry){
	entry->occupied = entry->pid = entry->startSec = entry->startNano
	= entry->serviceSec = entry->serviceNano = entry->eventWaitSec
	= entry->eventWaitNano = entry->blocked = 0;
}
//checks for empty rows in the PCB table
int PCBCheck(PCB* processTable){	
	for(int i = 0; i < 20; i++){
		if(processTable[i].occupied){
			return 0;
		}
	}
	return 1;
}
