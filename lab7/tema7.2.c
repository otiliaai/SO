#include <stdio.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <fcntl.h>

int main() {
    int fd1,fd2;
    char buf_trimis[100], buf_prim[100];

    fd1 = open("fifo1", O_WRONLY);
    fd2 = open("fifo2", O_RDONLY);

    printf("Introdu primul mesaj: ");

    while (1) {
        printf("\nP1: ");
        fgets(buf_trimis, sizeof(buf_trimis), stdin);
        write(fd1, buf_trimis, strlen(buf_trimis) + 1);
        read(fd2, buf_prim, sizeof(buf_prim));
        printf("P2: %s", buf_prim);
    } 
    close(fd1);
    close(fd2);
}