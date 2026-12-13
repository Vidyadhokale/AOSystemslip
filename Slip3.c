Q.5) Write a C program to find whether a given files passed through command line arguments are present in current directory or not.

#include <stdio.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
   if (argc < 2) {
      printf("Usage: %s <file1> <file2> ...\n", argv[0]);
      return 1;
   }

    for (int i = 1; i < argc; i++) {
       if (access(argv[i], F_OK) == 0) {
          printf("File '%s' is PRESENT in the current directory.\n", argv[i]);
       } else {
          printf("File '%s' is NOT present in the current directory.\n", argv[i]);
       }
    }
    return 0;
}



Sample Output $ ./a.out file1.txt file2.txt File 'file1.txt' is PRESENT in the current directory.
File 'file2.txt' is NOT present in the current directory.





Q.6) Write a C program which creates a child process and child process catches a signal SIGHUP, SIGINT and SIGQUIT
.The Parent process send a SIGHUP or SIGINT signal after every 3 seconds, at the end of 15 second parent send SIGQUIT signal to child and 
child terminates by displaying message "My Papa has Killed me!!!".



#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

void child_sig_handler(int sig) {
   if (sig == SIGHUP) {
      printf("Child: Caught SIGHUP signal!\n");
   } else if (sig == SIGINT) {
      printf("Child: Caught SIGINT signal!\n");
   } else if (sig == SIGQUIT) {
      printf("Child: My Papa has Killed me!!!\n");
      exit(0);
   }
}
int main() {
   pid_t pid = fork();

  if (pid == 0) {
     signal(SIGHUP, child_sig_handler);
     signal(SIGINT, child_sig_handler);
     signal(SIGQUIT, child_sig_handler);
     while (1) {
        pause();
     }
  } else {
     sleep(1); // Give child time to register handlers
     for (int i = 3; i <= 12; i += 3) {
        sleep(3);
        if (i % 6 == 0) {
           printf("Parent: Sending SIGINT at %ds...\n", i);
           kill(pid, SIGINT);
        } else {
           printf("Parent: Sending SIGHUP at %ds...\n", i);
           kill(pid, SIGHUP);
        }}
     sleep(3); // Reaches 15 seconds
     printf("Parent: Sending SIGQUIT at 15s...\n");
     kill(pid, SIGQUIT);
     wait(NULL);
  } return 0;

}




Sample Output Parent: Sending SIGHUP at 3s... 
Child: Caught SIGHUP signal! Parent: Sending SIGINT at 6s... 
Child: Caught SIGINT signal! Parent: Sending SIGHUP at 9s... 
Child: Caught SIGHUP signal! Parent: Sending SIGINT at 12s... 
Child: Caught SIGINT signal! Parent: Sending SIGQUIT at 15s... 
Child: My Papa has Killed me!!!






