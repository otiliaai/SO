#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <errno.h>
#include <string.h>

int main(int argc, char *argv[]) {
    printf("Pidul Parintelui %d\n", getpid());

    int shm_fd = shm_open("myshm", O_CREAT | O_RDWR, S_IRUSR | S_IWUSR);
    if (shm_fd < 0) {
        perror("Nu se poate crea memoria partajată");
        return errno;
    }
    size_t shm_size = 4096;
    if (ftruncate(shm_fd, shm_size) == -1) {
        perror("Nu se poate seta dimensiunea memoriei partajate");
        shm_unlink("myshm");
        return errno;
    }

    void *shm_ptr = mmap(0, shm_size, PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);
    if (shm_ptr == MAP_FAILED) {
        perror("Nu se poate mapa memoria partajată");
        shm_unlink("myshm");
        return errno;
    }

    size_t child_size = shm_size / (argc - 1);

    for (int i = 1; i < argc; i++) {
        pid_t pid_copil = fork();
        if (pid_copil < 0) {
            perror("fork");
            return errno;
        } 
        else if (pid_copil == 0) {
            char *child_ptr = (char*)shm_ptr + (i - 1) * child_size;
            int n = atoi(argv[i]);
            char buffer[256] = {0};

            sprintf(buffer, "%d : ", n);
            while (n != 1) {
                char temp[16];
                sprintf(temp, "%d ", n);
                strcat(buffer, temp);
                if (n % 2 == 0)
                    n /= 2;
                else
                    n = 3 * n + 1;
            }
            strcat(buffer, "1\n");

            sprintf(child_ptr, "%s", buffer);
            munmap(shm_ptr, shm_size);
            return 0;
        }
    }
    while (wait(NULL) > 0);
    printf("\nRezultatele din memoria partajată:\n");
    for (int i = 1; i < argc; i++) {
        char *child_ptr = (char*)shm_ptr + (i - 1) * child_size;
        printf("%s", child_ptr);
    }

    munmap(shm_ptr, shm_size);
    shm_unlink("myshm");
    printf("Parintele cu pid %d s-a terminat.\n", getpid());
    return 0;
}
