#include <stdio.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <time.h>

int main(void) {
    int fd;
    char buffer[512] = {0};

    fd = open("/tmp/chat_fifo", O_RDONLY);

    while (1) {
        time_t now;
        char *ts;
        int n = read(fd, buffer, sizeof(buffer));
        if (n <= 0) {
            break;
        }

        now = time(NULL);
        ts = ctime(&now);
        printf("[%s] %s", ts, buffer);

        if (strcmp(buffer, "quit\n") == 0 || strcmp(buffer, "quit") == 0) {
            break;
        }
    }

    close(fd);
    unlink("/tmp/chat_fifo");
    return 0;
}
