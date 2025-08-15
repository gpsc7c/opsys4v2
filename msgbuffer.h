#ifndef MSGBUF
#define MSGBUF
#define PERMS 0644
#include <sys/msg.h>
typedef struct msgbuffer {
	long mtype;
	char strData[100];
	int pidTermData;
	int timeData;
} msgbuffer;
#endif
