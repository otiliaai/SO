#define _POSIX_C_SOURCE 199309L
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>
#include <errno.h>


void handler(int signum) {
    pid_t pid;
    int status;
    
    while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
        printf("Proces copil terminat cu PID: %d\n", pid);
    }
}

int main(void) {
    struct sigaction sa = {0}; 
    sa.sa_handler = handler;
    sigemptyset(&sa.sa_mask);

    sigaction(SIGCHLD, &sa, NULL);

    printf("Părintele (%d) a pornit. Crează %d copii.\n", getpid(), 5);

    for (int i = 0; i < 30; i++) {
        pid_t pid = fork();

        if (pid == -1) {
            perror("Eroare la fork");
        }

        if (pid == 0) {
            printf("Copilul %d rulează...\n", getpid());
            sleep(3); 
            printf("Copilul %d se finalizează.\n", getpid());
            return 0;
        }
    }

    printf("Părintele așteaptă semnale...\n");
    while (1) {
        pause();  // uspendă execuția procesului până când primește orice semnal
    }

    return 0;
}