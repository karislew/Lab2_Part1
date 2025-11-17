#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>

void child_process();
// parent process
int main (){
  pid_t pid;
  int i; 
  //creating 2 child processes
  for (i = 0; i<2; i++){
    //fork() is creating a new process 
    pid = fork(); // stores two child pids
    if (pid == 0){
        //child process executes this path 
				child_process();
        //ensure the child does not continue running parents code
        exit(0);
    }
    else if (pid<0){ 
        perror("fork failed");
				exit(1);
    }
    //parent continues looping to fork the next child
  }

  for (i=0; i < 2; i++){
    int status;
    //wait returns PIDof completed child
    pid_t completed_pid = wait(&status);
    //extracts parents cod
    printf("Child Pid: %d has completed with exit status: %d\n", completed_pid, WEXITSTATUS(status));
  }
}

// run one child process
void child_process(){
  pid_t pid = getpid();
  pid_t parent_pid = getppid();
  srandom(time(NULL)^(pid <<16)); // seeding random number
  int n = 1 + (random() % 30); // random number no more than 30
  int i;
  for (i=0; i < n; i++){
    int time = 1 + (random() % 10); // sleep time no more than 10 seconds
    printf("Child Pid: %d is going to sleep for %d seconds!\n", pid, time);
    sleep(time); // sleep
    //child wakes up and reports
    printf("Child Pid: %d is awake!\nWhere is my Parent: %d?\n", pid, parent_pid); // print if awake
  }
  exit(0);
}


