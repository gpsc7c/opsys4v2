CC = g++ -g3 -ggdb
CFLAGS = -g3 -Wall -Wshadow
TARGET1 = worker
TARGET2 = oss

OBJS1 = worker.o
OBJS2 = oss.o

all:	$(TARGET1) $(TARGET2)

$TARGET1:	$(OBJS1)
	$(CC) -o $(TARGET1) $(OBJS1)

$TARGET2:	$(OBJS2)
	$(CC) -o $(TARGET2) $(OBJS2)

worker.o:	worker.cpp
	$(CC) $(CFLAGS) -c worker.cpp
oss.o:	oss.cpp increment.h
	$(CC) $(CFLAGS) -c oss.cpp increment.h PCBstruct.h textOut.h

clean:
	/bin/rm -f *.o *.gch $(TARGET1) $(TARGET2)
cleantxt:
	/bin/rm -f logfile.txt msgq.txt
