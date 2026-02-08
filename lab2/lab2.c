#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

int main(int argc,const char *argv[]) {
    int d1 = open(argv[1], O_RDONLY);
    if (d1 < 0) {
        perror("Error open file1");
    }

    int d2 = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (d2 < 0) {
        perror("Error open file2");
    }

    char* text[100];
    ssize_t bytes;
    bytes = read(d1, text, sizeof(text));
    if (bytes < 0) {
        perror("Error reading file1");
        close(d1);
        close(d2);
        return 1;
    }

    write(d2, text, bytes);

    close(d1);
    close(d2);
    return 0;
}