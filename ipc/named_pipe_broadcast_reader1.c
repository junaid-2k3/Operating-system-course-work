#include <stdio.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

int main(void) {
    int fd;
    char buffer[128] = {0};

    fd = open("/tmp/broadcast_fifo", O_RDONLY);

    while (1) {
        int n = read(fd, buffer, sizeof(buffer));
        if (n <= 0) break;
        printf("Reader1 got: %s", buffer);
        if (strcmp(buffer, "quit\n") == 0 || strcmp(buffer, "quit") == 0) break;
    }

    close(fd);
    return 0;
}
