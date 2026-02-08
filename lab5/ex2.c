#define _POSIX_C_SOURCE 199309L

#include <stdio.h>
#include <unistd.h>
#include <signal.h>

void handler(const int signum) {
    printf ("\nSemnal %d receptionat \n", signum );
}

int main(void) {

    struct sigaction sa = {0};
    sa.sa_handler = handler;
    sigemptyset (&sa.sa_mask );

    sigaction (SIGINT, &sa, NULL);

    printf("PID-ul procesului este: %d\n", getpid());
    printf("Ruleaza in bucla infinita");

    while (1) {
        sleep(1);
    }

    return 0; 
}