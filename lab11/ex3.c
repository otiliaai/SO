#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>


int a;
int m, k;

pthread_rwlock_t rw;    
pthread_mutex_t mtx; 
pthread_cond_t  cond;  

int waiting_writers = 0; //nr de scriitori care vor astepta
int active_writer = 0; //ptu a vrif dc un sctiior scrie acum

void* reader(void* arg) {
    int id = *(int*)arg;

    pthread_mutex_lock(&mtx);

    while (waiting_writers > 0 || active_writer) {
        pthread_cond_wait(&cond, &mtx);
    }
    pthread_mutex_unlock(&mtx);
 
    pthread_rwlock_rdlock(&rw);
    int val = a;
      printf("Reader %d read a = %d\n", id, val);
    pthread_rwlock_unlock(&rw);

    return NULL;
}

void* writer(void* arg) {
    int id = *(int*)arg;

    // anunt ca a venit un scriitor
    pthread_mutex_lock(&mtx);
    waiting_writers++;
    while (active_writer) {
        pthread_cond_wait(&cond, &mtx);
    }
    pthread_mutex_unlock(&mtx);

    pthread_rwlock_wrlock(&rw);
    pthread_mutex_lock(&mtx);
    waiting_writers--;
    active_writer = 1;
    pthread_mutex_unlock(&mtx);

    a = id;
    printf("Writer %d wrote a = %d\n", id, a);

    pthread_mutex_lock(&mtx);
    active_writer = 0;
    pthread_mutex_unlock(&mtx);
    pthread_rwlock_unlock(&rw);

    pthread_mutex_lock(&mtx);
    pthread_cond_broadcast(&cond);
    pthread_mutex_unlock(&mtx);

    return NULL;
}

int main(void) {
    scanf("%d %d %d", &a, &m, &k);

    pthread_mutex_init(&mtx, NULL);
    pthread_cond_init(&cond, NULL);
    pthread_rwlock_init(&rw, NULL);

    pthread_t r[m], w[k];
    int rid[m], wid[k];

    for (int i = 0; i < m; i++) {
        rid[i] = i;
        pthread_create(&r[i], NULL, reader, &rid[i]);
    }

    for (int i = 0; i < k; i++) {
        wid[i] = i + 1; 
        pthread_create(&w[i], NULL, writer, &wid[i]);
    }

    for (int i = 0; i < m; i++) 
        pthread_join(r[i], NULL);
    for (int i = 0; i < k; i++) 
        pthread_join(w[i], NULL);

    pthread_rwlock_destroy(&rw);
    pthread_mutex_destroy(&mtx);
    pthread_cond_destroy(&cond);
    return 0;
}
