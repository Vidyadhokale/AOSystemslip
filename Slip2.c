Q.3) Write a C program to find file properties such as inode number, number of hard link, File permissions, File size, File access 
and modification time and so on of a given file using stat() system call.

#include <stdio.h>
#include <sys/stat.h>
#include <time.h>

int main(int argc, char *argv[]) {
   struct stat st;
   if (argc != 2) {
      printf("Usage: %s <filename>\n", argv[0]);
      return 1;
   }

    if (stat(argv[1], &st) < 0) {
       perror("stat");
       return 1;
    }

    printf("File: %s\n", argv[1]);
    printf("Inode Number: %lu\n", st.st_ino);
    printf("Number of Hard Links: %lu\n", st.st_nlink);
    printf("File Size: %ld bytes\n", st.st_size);
    printf("File Permissions: ");
    printf((S_ISDIR(st.st_mode)) ? "d" : "-");
    printf((st.st_mode & S_IRUSR) ? "r" : "-");
    printf((st.st_mode & S_IWUSR) ? "w" : "-");
    printf((st.st_mode & S_IXUSR) ? "x" : "-");
    printf((st.st_mode & S_IRGRP) ? "r" : "-");
    printf((st.st_mode & S_IWGRP) ? "w" : "-");
    printf((st.st_mode & S_IXGRP) ? "x" : "-");
    printf((st.st_mode & S_IROTH) ? "r" : "-");
    printf((st.st_mode & S_IWOTH) ? "w" : "-");
    printf((st.st_mode & S_IXOTH) ? "x\n" : "-\n");

    printf("Last Access Time: %s", ctime(&st.st_atime));
    printf("Last Modification Time: %s", ctime(&st.st_mtime));
    return 0;
}

Sample Output $ ./a.out file1.txt File: file1.txt 
Inode Number: 123456Number of Hard Links: 1 File Size: 25 bytes 
File Permissions:-rw-r--r-- 
Last Access Time: Wed Nov 18 10:30:00 2026
Last Modification Time: Wed Nov 18 10:25:00 2026



Q 4    Q.4) Write a C program that catches the ctrl-c (SIGINT) signal for the first time and display the appropriate message
          and exits on pressing ctrl-c again.

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

void sigint_handler(int sig) {
  printf("\nCaught Ctrl-C (SIGINT) for the first time! Press Ctrl-C again to exit.\n");
  signal(SIGINT, SIG_DFL); // Reset to default action
}

int main() {
   signal(SIGINT, sigint_handler);
   printf("Running... Press Ctrl-C.\n");
   while (1) {
      sleep(1);
   }
   return 0;
}


Sample Output Running... Press Ctrl-C.
^C Caught Ctrl-C (SIGINT) for the first time! Press Ctrl-C again to exit. 
^C
