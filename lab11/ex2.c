#include <stdio.h>
#include <pthread.h>

int a;
int m, k;

pthread_rwlock_t rw;


void* reader(void* arg) {
    int id=*(int*)arg;

    pthread_rwlock_rdlock(&rw);
    int x =a;
    printf("Reader %d read a = %d\n", id, x);
    pthread_rwlock_unlock(&rw);

    return NULL;
}

void* writer(void* arg) {
    int id = *(int*)arg;

    pthread_rwlock_wrlock(&rw);
    a = id;
    printf("Writer %d wrote a = %d\n", id, a);
    pthread_rwlock_unlock(&rw);

    return NULL;
}

int main() {
    scanf("%d %d %d", &a, &m, &k);

    pthread_t r[m], w[k]; 
    int rid[m], wid[k];

    pthread_rwlock_init(&rw, NULL);

    //cititorii
    for (int i=0; i<m; i++) {
        rid[i] = i+1;
        pthread_create(&r[i], NULL, reader, &rid[i]);
    }

    //scriitorii 
    for (int i=0; i<k; i++) {
        wid[i] = i+1;
        pthread_create(&w[i], NULL, writer, &wid[i]);
    }

    for (int i=0; i<m; i++) {
        pthread_join(r[i], NULL);
    }

    for (int i=0; i<k; i++) {
        pthread_join(w[i], NULL); }

    pthread_rwlock_destroy(&rw);

    return 0;
}
