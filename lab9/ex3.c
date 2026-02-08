#include <stdio.h>
#include <errno.h>
#include <pthread.h>

int a = 0;
int n = 1000000;

void *incrementare(void *arg) {
    for (int i = 0; i < n; i++) {
        a++;
    }
    return NULL;
}

int main() {
    pthread_t t1, t2;
    if (pthread_create(&t1, NULL, incrementare, NULL) != 0) {
        perror("Eroare la crearea thread-ului 1");
        return errno;
    }
    if (pthread_create(&t2, NULL, incrementare, NULL) != 0) {
        perror("Eroare la crearea thread-ului 2");
        return errno;
    }
     
    if (pthread_join(t1, NULL) != 0) {
        perror("Eroare la asteptarea thread-ului 1");
        return errno;
    }
    if (pthread_join(t2, NULL) != 0) {
        perror("Eroare la asteptarea thread-ului 2");
        return errno;
    }

    printf("Valoarea lui a este: %d\n", a);
    return 0;
}