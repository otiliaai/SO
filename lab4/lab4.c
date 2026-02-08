#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

void afisare_fisiere(){
        printf("Pidul propriu este %d\n", getpid());
        pid_t pid_copil = fork();
        printf("Pidul copilului este %d\n", pid_copil);

        if(pid_copil < 0){
            perror("Eroare la creare proces copil");
        }
        else if(pid_copil == 0){
            char *argv[] = {"usr/bin/ls", "-l",NULL};
            execve("/bin/ls", argv, NULL);
            perror("Eroare la executarea comenzii ls");
        }
        else{

            wait(NULL); 
            printf("Procesul copil cu pid %d s-a terminat.\n", pid_copil);
        }
}

int main(){
    afisare_fisiere();
    
}