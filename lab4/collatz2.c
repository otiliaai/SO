#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char *argv[]) {
    printf("Pidul Parintelui %d\n", getpid());
    for (int i = 1; i < argc; i++) {
        pid_t pid_copil = fork();
        if (pid_copil < 0) {
            perror("Eroare la creare proces copil");
        } 
        else if (pid_copil == 0) {
            int n = atoi(argv[i]);
            printf("%d : ", n);
            while (n != 1) {
                printf("%d ", n);
                if (n % 2 == 0)
                    n = n / 2;
                else
                    n = 3 * n + 1;
            }
            printf("1\n"); 
            return 0; // Terminarea procesului copil ca sa nu intre iar in for
        }

        else {
            wait(NULL);
            printf("\nProcesul copil cu pid %d s-a terminat.\n", pid_copil);
        }
    }
    printf("Parintele cu pid %d s-a terminat.\n", getpid());

}