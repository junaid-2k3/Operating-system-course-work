#include <stdio.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

int main(void) {
    int fd;
    int i;
    char msg[64];

    mkfifo("/tmp/broadcast_fifo", 0666);
    fd = open("/tmp/broadcast_fifo", O_WRONLY);

    for (i = 1; i <= 5; i++) {
        snprintf(msg, sizeof(msg), "Message %d\n", i);
        write(fd, msg, strlen(msg) + 1);
    }

    write(fd, "quit\n", 6);

    close(fd);
    return 0;
}
