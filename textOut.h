#include <stdio.h>
//help, could probably be in an "oss_utils" header file along with the PCB related files
void help(){
	printf("The purpose of this program is to test the fork "
		"and child program features\nwith regard to shared."
		"memory and timers,\n"
		"The child programs (workers) will have to request access to\n"
		"a simulated system clock through communication with the oss.\n"
		"It will take in numbers based on options selected and output\n"
		"notation from the parent into a logfile.\n" 
		"All options excluding h must be\n"
		"followed by a number or excluded, at which point a default"
		"will be used.\n"
		"-h: Help command, view the help instructions,\n"
		"    Which is what you are viewing right now.\n"
		"-n: This number will indicate how many child\n"
		"    programs will be launched in total.\n"
		"-s: This number will indicate how many child\n"
		"    programs will be active simultaneously.\n"
		"-t: Sets amount of time in seconds the\n"
		"    children will run by simulated clock.\n"
		"-i: Maximum interval in milliseconds between forking new\n"
	        "    worker processes.\n"
		"-f: File name for the main file's log output\n"
"Defaults for each argument: -n:5, -s:4, -t:5, -i:100, -f:logfile.txt\n");
}
void outLogRcv(FILE* logfile, int msgTracker, int pid, int sec, int nano){
	fprintf(logfile, "OSS: Received message from worker %d"
		"PID %d at time %d:%d\n",msgTracker, pid, sec, nano);
	fprintf(stdout, "OSS: Received message from worker %d " 
		"PID %d at time %d:%d\n", msgTracker, pid, sec, nano);
}
void outLogSnd(FILE* logfile, int msgTracker, int pid, int sec, int nano){
	fprintf(logfile, "OSS: Sending message to worker %d "
		"PID %d at time %d:%d\n", msgTracker, pid, sec, nano);
	fprintf(stdout, "OSS: Sending message to worker %d "
		"PID %d at time %d:%d\n", msgTracker, pid, sec, nano);
}
