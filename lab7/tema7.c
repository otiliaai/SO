#include <stdio.h>
#include <unistd.h>
#include <errno.h>

int main() {
    int fd[2];
    pid_t pid;

    if (pipe(fd) == -1) {
        perror("Eroare la crearea pipe-ului");
        return errno;
    }

    pid = fork();
    if (pid < 0) {
        perror("Eroare la fork");
        return errno;
    }
    else if (pid == 0) {
        close(fd[1]); //cap. de scriere
        int number; //variabila care sa mi tina numarul citit
        int suma = 0;
        while (read(fd[0], &number, sizeof(int)) > 0) {
            suma += number;
        }
        printf("Suma numerelor citite este: %d\n", suma);
        close(fd[0]); //cap. de citire
    
    } 
    else {
       close(fd[0]); //cap. de citire 
       int numbers[] = {5, 10, 15, 20};
        for (int i = 0; i < 4; i++) {
            write(fd[1], &numbers[i], sizeof(int));
        }
        close(fd[1]); //cap. de scriere
        
    }
}