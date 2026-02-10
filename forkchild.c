#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>

int main() {
    pid_t pid;

    // Create child process
    pid = fork();

    if (pid < 0) {
        // Error case
        perror("fork failed");
        exit(1);
    } else if (pid == 0) {
        // Child process: run "ls"
        printf("Child process running 'ls'...\n");
        execlp("ls", "ls", NULL);

        // If exec fails
        perror("exec failed");
        exit(1);
    } else {
        // Parent process
        printf("Parent process: child created with PID %d\n", pid);
    }

    return 0;
}
