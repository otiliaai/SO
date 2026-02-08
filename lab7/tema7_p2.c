#include <stdio.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <fcntl.h>

int main() {
    int fd1, fd2;
    char buf_trimis[100];
    char buf_primit[100];

    fd1 = open("fifo1", O_RDONLY);
    fd2 = open("fifo2", O_WRONLY);

    printf("Chat B pornit (Asteapta mesaj de la A)\n");

    while(1) {
        read(fd1, buf_primit, sizeof(buf_primit));
        printf("P1: %s", buf_primit); 
        printf("P2: ");
        fgets(buf_trimis, 100, stdin);
        
        write(fd2, buf_trimis, strlen(buf_trimis) + 1);
    }

    close(fd1);
    close(fd2);
    return 0;
}