#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <fcntl.h>
#include <sys/wait.h>


int main(){
    
    int s[2];
    socketpair(AF_UNIX, SOCK_STREAM, 0, s); //două socket-uri distincte care se comportă exact ca un singur tub cu două capete

    pid_t pid_parinte = getpid();
    pid_t pid_copil = fork();
    char buffer[100];

    if (pid_copil < 0) {
        perror("Fork");
     
    }
    else if (pid_copil == 0) {
        //COPIL
        int fd = open("mesaj_copil.txt", O_RDONLY);
        int bytes_read = read(fd, buffer, sizeof(buffer));
        close(fd);
        ////VA FOLOSI S[1] PENTRU SCRIERE CITIRE

        ///SCRIU MESAJ COPIL
        close(s[0]); //închidem capătul nefolosit al socket-ului
        write(s[1], buffer, bytes_read); //scriu msj in socket ptu parinte

        int bytes_received = read(s[1], buffer, sizeof(buffer));
        printf("Mesaj de la parinte: %.*s\n", bytes_received, buffer);
        close(s[1]);
        
    } 
    else {
        //PARINTE 
        ///VA FOLOSI S[0] PENTRU CITIRE SCRIEERE
        close(s[1]); //închidem capătul nefolosit al socket-ului
        ////CITESC MSJ DE LA COPIL
        int bytes_received = read(s[0], buffer, sizeof(buffer));
        printf("Mesaj de la copil: %.*s\n", bytes_received, buffer);

        int fd = open("mesaj_parinte.txt", O_RDONLY);
        int bytes_read = read(fd, buffer, sizeof(buffer));
        close(fd);
        ///SCRIU MSJ PARINTE
        write(s[0], buffer, bytes_read); //scriu msj in socket ptu copil

        close(s[0]);
    }

}