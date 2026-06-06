#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>

int main(int argc, char* argv[])
{
    if (argc != 2)
    {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    int fd = open(argv[1], O_RDONLY);
    if (fd == -1)
    {
        perror("Error opening file");
        return 1;
    }

    char buffer[1000];
    ssize_t bytesRead = read(fd, buffer, sizeof(buffer));

    if (bytesRead == -1)
    {
        perror("Read error");
        close(fd);
        return 1;
    }

    for (int i = bytesRead - 1; i >= 0; i--)
    {
        write(1, &buffer[i], 1); // write to stdout
    }

    write(1, "\n", 1);

    close(fd);
    return 0;
}