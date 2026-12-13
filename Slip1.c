Q-1    Q.1) Take multiple files as Command Line Arguments and print their inode numbers and file types.
#include <stdio.h>
#include <sys/stat.h>
int main(int argc, char *argv[]) {
    struct stat fileStat;
    if (argc < 2) {
        printf("Usage: %s <file1> <file2> ...\n", argv[0]);
        return 1;
    }
    for (int i = 1; i < argc; i++) {
        if (stat(argv[i], &fileStat) < 0) {
             perror(argv[i]);
             continue;
        }
        printf("File: %s | Inode: %lu | Type: ", argv[i], fileStat.st_ino);
        if (S_ISREG(fileStat.st_mode)) printf("Regular File\n");
        else if (S_ISDIR(fileStat.st_mode)) printf("Directory\n");
        else if (S_ISCHR(fileStat.st_mode)) printf("Character Device\n");
        else if (S_ISBLK(fileStat.st_mode)) printf("Block Device\n");
        else if (S_ISFIFO(fileStat.st_mode)) printf("FIFO/Pipe\n");
        else if (S_ISLNK(fileStat.st_mode)) printf("Symbolic Link\n");
        else if (S_ISSOCK(fileStat.st_mode)) printf("Socket\n");
        else printf("Unknown\n");
    }       return 0;
}
Sample Output $
./a.out file1.txt mydir File: file1.txt 
  | Inode: 123456 | Type: Regular File File: mydir | Inode: 123789 | Type: Directory




Q-2     Q.2) Write a C program to send SIGALRM signal by child process to parent process and parent process make a provision 
          to catch the signal and display alarm is fired. (Use kill, fork, signal and sleep system call).

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

void alarm_handler(int sig) {
  printf("Parent: Alarm is fired! (Caught SIGALRM)\n");
}

int main() {
   pid_t pid;
   signal(SIGALRM, alarm_handler);

  pid = fork();
  if (pid < 0) {
     perror("fork failed");
     exit(1);
  } else if (pid == 0) {
     // Child process
     printf("Child: Sleeping for 3 seconds before sending SIGALRM...\n");
     sleep(3);
     kill(getppid(), SIGALRM);
     exit(0);
  } else {
     // Parent process
     printf("Parent: Waiting for signal from child...\n");
     pause(); // Wait until a signal is caught
     wait(NULL);
  }
  return 0;
}
