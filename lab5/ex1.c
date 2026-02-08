#include <stdio.h>
#include <unistd.h>
#include <signal.h>

int main() {
    printf("PID-ul procesului este: %d\n", getpid());
    printf("Ruleaza in bucla infinita. Apasati Ctrl-C\n");

    while (1) {
        sleep(1);
    }

    return 0; 
}