#include <stdio.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

int main(void) {
    int fd;
    char buffer[512];

    mkfifo("/tmp/chat_fifo", 0666);

    fd = open("/tmp/chat_fifo", O_WRONLY);

    while (1) {
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            break;
        }
        write(fd, buffer, strlen(buffer) + 1);
        if (strcmp(buffer, "quit\n") == 0) {
            break;
        }
    }

    close(fd);
    return 0;
}
