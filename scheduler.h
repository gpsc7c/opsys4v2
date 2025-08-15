#ifndef SCHEDULER
#define SCHEDULER
#include increment.h
pid_t scheduler(PCB *pstbl, PSQ* blockQ, PSQ* readyQ, int* times){
	double tmp, current, total;
	sortQs(pstbl, readyQ, blockQ);
	double scheduled = 0;
	for(int i = 0; i < 20; ++i){
		current = blockQ[i]->
		if(intervalCheck(times[0], times[1], blockQ[i]->timeAtWaitSec, blockQ->timeAtWaitNano
	}
	for(int i = 0; i < 20; ++i){
		if readyQ[i];
	}
	return scheduled;
}
void sortQs(PCB *pstbl, PSQ* block, PSQ* rdy){
	int insert;
	int needsInsert = 1;
	for(int i = 0; i < 20; ++i){
		needsInsert = 1;
		for int(j = 0; j < 20; ++j){
			//updates the ready Q
			if(pstbl[i]->pid != 0 && rdy[j]->pid == pstbl[i]->pid){
				needsInsert = 0;
				break;
			}
			if(pstbl[i]->pid != 0 && block[j]->pid == pstbl[i]->pid){
				needsInsert = 0;
				break;
			}
		}
		if(needsInsert == 1){
			for int(j = 0; j < 20; ++j){
				if(rdy[j].pid == 0)
			}
		}
	}
	
}
#endif