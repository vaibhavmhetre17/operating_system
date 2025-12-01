// Program to demonstrate system calls:
// 1) Process related: fork(), wait()
// 2) File related: open(), read(), write(), close()

#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>

int main() {
    int fd;
    pid_t pid;
    char buffer[100];
    int n;

    // -------- Process related system calls: fork(), wait() --------
    pid = fork();   // create child process

    if (pid < 0) {
        printf("Fork failed\n");
        return 1;
    }

    if (pid == 0) {
        // -------- CHILD PROCESS --------
        printf("Child process: PID = %d\n", getpid());

        // -------- File related system calls: open(), write(), close() --------
        fd = open("demo.txt", O_CREAT | O_WRONLY | O_TRUNC, 0644);
        if (fd < 0) {
            printf("File open error in child\n");
            return 1;
        }

        char msg[] = "Hello from child process\n";
        write(fd, msg, sizeof(msg) - 1);   // write into file
        close(fd);                         // close file

    } else {
        // -------- PARENT PROCESS --------
        printf("Parent process: PID = %d, waiting for child...\n", getpid());

        wait(NULL);   // wait for child to finish

        // -------- File related system calls: open(), read(), close() --------
        fd = open("demo.txt", O_RDONLY);
        if (fd < 0) {
            printf("File open error in parent\n");
            return 1;
        }

        n = read(fd, buffer, sizeof(buffer) - 1);  // read from file
        buffer[n] = '\0';

        printf("Parent read from file: %s", buffer);

        close(fd);   // close file
    }

    return 0;
}




cd "/mnt/c/Users/vaibhav/Desktop/os programs"

 gcc syscalls.c -o sys
 
 ./sys