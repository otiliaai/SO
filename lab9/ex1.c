#include <stdio.h>
#include <string.h>
#include <pthread.h>
#include <errno.h>

char buf[1000];
char *sir;

void* inversare(void *arg){
    for(int i = 0; i < strlen(sir); i++)
        buf[i] = sir[strlen(sir) - i - 1];
    buf[strlen(sir)] = '\0';    
    return NULL;
}

int main( int argc, char *argv[] ) {
    pthread_t t;
    sir = argv[1];

    if (pthread_create(&t, NULL, inversare, NULL) != 0){
        perror("Eroare la crearea thread-ului");
        return errno;
    };

    if (pthread_join(t, NULL)){
        perror("Eroare la asteptarea thread-ului");
        return errno;
    };
    printf("Sirul inversat este: %s\n", buf);
    return 0;
}