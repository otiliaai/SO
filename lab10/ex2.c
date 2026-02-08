#include <stdio.h>
#include <pthread.h>
#include <errno.h>
#include <semaphore.h>

#define N 5

struct barrier {
    int count; //cate thread uri au ajuns
    int total; //nr tot care trb sa ajunga
    pthread_mutex_t mtx;
    sem_t sem;
};

struct barrier b;

void barrier_point() {
    pthread_mutex_lock(&b.mtx);
    b.count++;
    if (b.count == b.total) {
        //cand ajunge ultimul trebuie sa le elibereze pe toate
        for (int i = 0; i < b.total; i++) {
            sem_post(&b.sem);
        }
    }
    pthread_mutex_unlock(&b.mtx);
    sem_wait(&b.sem);
}

void *tfun(void* v){

int *tid = (int*)v ;
printf ("%d reached the barrier \n",*tid );
barrier_point ();
printf ("%d passed the barrier \n",* tid );
return NULL ;
}

int main ( )
{
    pthread_t threads[N];
    int t[N];

    b.count = 0;
    b.total = N;
    pthread_mutex_init (&b.mtx,NULL);
    sem_init (&b.sem,0,0);

    for (int  i=0; i<N; i++) {
        t[i] = i;
        pthread_create (&threads[i],NULL, tfun , &t[i] );
    }

    for (int i=0; i<N; i++) {
        pthread_join (threads[i],NULL);
    }

    pthread_mutex_destroy (&b.mtx );
    sem_destroy (&b.sem );

    return 0 ;
}
