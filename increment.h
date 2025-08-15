#ifndef INCREMENTER
#define INCREMENTER
#include <stdlib.h>
//probably could shorten. but being accurate to nanoseconds
#ifndef SECOND
#define second 1000000000
#endif
//increments the clock by 250 milliseconds
void incrementClock(int *secs, int used){
	secs[1] += used;
	if(secs[1] >= second){
		secs[1] = 0;
		secs[0]+= 1;
	}
}
//increments the clock whenever oss does something
//blocked is a flag as to 
void incrementClock(int *secs, bool blocked){
	if(!blocked){secs[1] += 1000;}
	if(blocked){secs[1] += 5000;}
	if(secs[1] >= second){
		secs[1] = 0;
		secs[0]+= 1;
	}
}
//check if enough time has passed, used for both event wait 
//and to check to see if a new user can be launched
int intervalCheck(int sec, int nano, int preSec, int preNano, int sIvl, int nIvl){
	if((sec - preSec > sIvl) && (nano - preNano > nIvl)){return 1;}
	if(sec - preSec > sIvl + 1){return 1;}
	return 0;
}
#endif
