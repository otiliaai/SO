#include <stdio.h>
#include <pthread.h>

int n1, m1, n2, m2;

int a[100][100];
int b[100][100];
int c[100][100];

void* calculare_element(void* arg)
{
    int index = *(int*)arg; //arg este adresa deci cast la int + dereferentiere

    int i = index / m2;//rand
    int j = index % m2;//coloana

    int suma = 0;
    for (int k = 0; k < m1; k++)
        suma += a[i][k] * b[k][j];

    c[i][j] = suma;
    return NULL;
}

int main()
{
    scanf("%d %d", &n1, &m1);
    for (int i = 0; i < n1; i++)
        for (int j = 0; j < m1; j++)
            scanf("%d", &a[i][j]);

    scanf("%d %d", &n2, &m2);
    for (int i = 0; i < n2; i++)
        for (int j = 0; j < m2; j++)
            scanf("%d", &b[i][j]);

    pthread_t threads[n1 * m2];
    int index[n1 * m2];

    int k = 0;
    for (int i = 0; i < n1; i++)
        for (int j = 0; j < m2; j++) {
            index[k] = k;
            pthread_create(&threads[k], NULL, calculare_element, &index[k]);
            k++;
        }

    for (int i = 0; i < n1 * m2; i++)
        pthread_join(threads[i], NULL);

    for (int i = 0; i < n1; i++) {
        for (int j = 0; j < m2; j++)
            printf("%d ", c[i][j]);
        printf("\n");
    }

    return 0;
}

// 2 3
// 1 2 3
// 4 5 6

// 3 2
// 7 8
// 9 10
// 11 12

// 58 64
// 139 154
