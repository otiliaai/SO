#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>

#define PORT 5000
#define BUF_SIZE 1024

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUF_SIZE];

    ///creare socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);    
    if (sockfd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    ///configurare server
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET; 
    server_addr.sin_port = htons(PORT);

    ///convertire ip string -> binar
    if (inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr) <= 0) {
        perror("inet_pton");
        close(sockfd);
    }

    ///conectare la server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr))<0) {
        perror("connect");
        close(sockfd);
    }
    
    printf("Introduceti mesajul: ");

    while(1) {
        fgets(buffer, BUF_SIZE, stdin);

        ///trimitere mesaj la server
        ssize_t bytes_sent = send(sockfd, buffer, strlen(buffer), 0);
        if (bytes_sent < 0) {
            perror("send");
            break;
        }

        ///primire raspuns de la server
        ssize_t bytes_received = recv(sockfd, buffer, BUF_SIZE - 1, 0);
        if (bytes_received < 0) {
            perror("recv");
            break;
        } else if (bytes_received == 0) {
            printf("Serverul a inchis conexiunea.\n");
            break;
            //sa fac intrerupere
        }

        printf("Raspuns de la server: %s", buffer);
        printf("Introduceti mesajul: ");
    }
    
    ///inchidere socket
    close(sockfd);
    return 0;

    
}


