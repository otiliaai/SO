#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

int main(int argc, const char* argv[]) {
    int descriptor1 = open(argv[1], O_RDONLY);
    if (descriptor1 < 0) {
        perror("Eroare la deschiderea fisierului foo");
    }
    int descriptor2 = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644);
     if (descriptor1 < 0) {
        perror("Eroare la deschiderea fisierului bar");
    }

    char* text[1000];
    ssize_t bytes;
    bytes = read(descriptor1, text, sizeof(text));
    write(descriptor2, text, bytes);
    close(descriptor1);
    close(descriptor2);
    return 0;

}

