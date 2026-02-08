//semafor
#include <stdio.h>
#include <pthread.h>
#include <errno.h>


#define MAX_RESOURCES 5
int available_resources = MAX_RESOURCES ;

pthread_mutex_t mtx ;

int decrease_count ( int count )
{
    pthread_mutex_lock (&mtx);
    if ( available_resources < count ){
        pthread_mutex_unlock(&mtx);
        return -1;
    }
    else{
        available_resources -= count ;
        printf("Got %d resources, remaining: %d\n", count, available_resources);
        pthread_mutex_unlock(&mtx);
    }
    return 0;
}

int increase_count (int count )
{
    pthread_mutex_lock (&mtx);
    available_resources += count ;
    printf("Released %d resources, remaining: %d\n", count, available_resources);
    pthread_mutex_unlock(&mtx);

    return 0;
}

void* worker(void* arg)
{
    int cnt = *(int*)arg;

    if (decrease_count(cnt) == 0) {
        increase_count(cnt);
    }
    return NULL;
}


int main ( )
{
    if (pthread_mutex_init(&mtx , NULL )) {
    perror (NULL);
    return errno ;
    }

    pthread_t threads[5];
    //resursele pe care le cere fiecare thread
    int v[5] = {2, 2, 1, 3, 2};

    for (int i = 0; i < 5; i++) {
        pthread_create(&threads[i], NULL, worker, &v[i]);
    }

    for (int i = 0; i < 5; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy (&mtx) ;
    return 0;
}