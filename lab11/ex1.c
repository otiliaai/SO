#include <stdio.h>
#include <pthread.h>
#include <errno.h>
#include <semaphore.h>

#define N 5

struct barrier {
    int count; //cate thread uri au ajuns
    int total; //nr tot care trb sa ajunga
    pthread_mutex_t mtx;
    pthread_cond_t cond;
};

struct barrier b;

void barrier_point() {
    pthread_mutex_lock(&b.mtx); 
    b.count++;
    if (b.count == b.total) { //trezeste toate threaduri carre asteapta cond
        pthread_cond_broadcast(&b.cond); 
    }   
    while (b.count < b.total) {
        pthread_cond_wait(&b.cond, &b.mtx); //blocheaza threadurile pana ajung toate
    }
    pthread_mutex_unlock(&b.mtx);
    
}

void* tfun ( void* v )
{
int* tid = (int*)v ;
printf ("%d reached the barrier \n",*tid );
barrier_point ();
printf ("%d passed the barrier \n",*tid );
return NULL ;
}

int main ( )
{
    pthread_t threads[N];
    int t[N];

    b.count = 0;
    b.total = N;
    pthread_mutex_init (&b.mtx,NULL);
    pthread_cond_init (&b.cond,NULL);


    for (int  i=0; i<N; i++) {
        t[i] = i;
        pthread_create (&threads[i], NULL , tfun , &t[i] );
    }

    for ( int i=0; i<N; i ++) {
        pthread_join ( threads[i], NULL );
    }

    pthread_mutex_destroy (&b.mtx );
    pthread_cond_destroy (&b.cond );

    return 0 ;
}
