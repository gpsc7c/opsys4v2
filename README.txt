///////////////////////////////////////////////////////////////////////////////
//Programmer:		Gregory Shelton
//Class:		CS 4760
//Instructor:		Mark Hauschild
//Date Started:		09/09/2024
//Date Readme 1st cmplt:09/17/2024
//Notes:		2nd project, timer shared memory communication.
//Invocation:		./oss [hn:s:t:i:]
//			./oss -n 7 -s 2 -t 4 -i 300 -f logfile
//			would activate 7 workers, allowing 2 to run at a time,
//			for 1-4 seconds each, with one being launched every 300
//			milliseconds, outputting oss's output to a file named
//			"logfile"
//			(Note that all arguments must be numbers, h is optional
//			for help manual.)
///////////////////////////////////////////////////////////////////////////////
Purpose is to fork several executables [user] off of initial executable [oss].
This is to be done on a timer, synched between OSS, which increments the timer, and the workers, who read the timer, by a message passing system, output the 
coordination and PCB table to a log file.
		-h: Calls help manual
		-n: Sets number of processes to fork off
		-s: Sets number of processes to allow to run at a time
		-t: Sets amount of time in seconds maximum that a worker can be 		    allowed to run for within a random between 1 and -t arg.
		-i: Interval in milliseconds between forking new worker 
		    processes
		-f: Name of log file 
		Defaults: -n:5, -s:4, -t:5, -i:100, -f:logfile.txt.
///////////////////////////////////////////////////////////////////////////////
Actions taken:
		Still unhappy with the amount of code in oss, would still 
		like to section it off further into more headers in the future.
		PCBStruct.h is not included in make as nothing needs to touch 
		it. Had issues with stopping on last msgrcv in main, but this
		fixed itself with proper formatting of the msgrcv and msgsnd,
		as well as ensuring they were only being sent in tight lockstep
		Tidied up some multiple-stage stepthroughs to make the main 
		loop cleaner.
