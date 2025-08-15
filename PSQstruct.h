#ifndef PSQUE
#define PSQUE
#include <unistd.h>
#include <stdio.h>
struct PSQ {
	pid_t pid;
	double timeShare;
};
void PSQCreate(PSQ* psq, pid_t pid, double timeSh){
	psq->pid = pid;
	psq->timeShare = timeSh;
}
void PSQUpdate(PSQ* psq, double timeSh){
	psq->timeShare = timeSh;
}
#endif
