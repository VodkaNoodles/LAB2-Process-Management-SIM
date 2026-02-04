#include <stdio.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdlib.h>



int main(){
  
  int normalZero = 0;
  int normalNoZero = 0;
  int signaled=0;
  
  pid_t childPids[15];
  
  //command for each child
  char *commands[15][4] = {
    {"ls",NULL},
    {"date",NULL},
    {"whoami",NULL},
    {"pwd",NULL},
    {"uname", "-a",NULL},
    {"echo", "Hello saul",NULL},
    {"sleep", "1",NULL},
    {"ps", NULL},
    {"uptime",NULL},
    {"df","-h",NULL},
    {"yeet",NULL},
    {"yeet2",NULL},
    {"echo", "this will abort",NULL},
    {"echo", "this also aborts",NULL},
    {"id", NULL}
  };
  
  printf("Parent PID= %d\n",getpid());

  //loop makes 15 child processes
  for(int i = 0; i<15;i++){
    pid_t pid = fork();
    
    if(pid == 0){
      printf("Child #%d | PID=%d | Command=%s\n",
        i, getpid(), commands[i][0]);
      
      //abort childern at indexes 12 and 13
      if(i==12 || i==13){
        abort();
      } 
    execvp(commands[i][0], commands[i]);
    
    
    //if execvp fails
    perror("execvup failed");
    exit(127);
   }
    else if (pid>0){
      childPids[i] = pid;
    }else{
    
      perror("fork failed");
      exit(1);
    }
  }
  //parent waits for children processes
  for (int i=0; i<15; i++){
    int status;
    pid_t pid = waitpid(childPids[i], &status, 0);
    
    if (WIFEXITED(status)){
      int code = WEXITSTATUS(status);
      printf("Parent: child #%d (PID%d) exited normal with code %d\n",
        i, pid, WEXITSTATUS(status));
        
        if(code ==0){
          normalZero++; 
        }else{
          normalNoZero++;
        }
    }else if(WIFSIGNALED(status)) {
      int sig=WTERMSIG(status);
      printf("Parent: child #%d (PID%d) terminated with signal %d\n",
        i, pid, sig);
        signaled++;
        
    }
  }
  
  printf("\n===========SUMMARY===============\n");
  printf("Normal Exit = %d\n", normalZero);
  printf("Normal Exit(No Zero) = %d\n", normalNoZero);\
  printf("Termination via signal = %d\n", signaled);
  
  
  return 0; 
}

