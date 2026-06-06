#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>

int main()
{
    char buffer[500];

    // Read from stdin (FD = 0)
    ssize_t bytesRead = read(0, buffer, sizeof(buffer));

    if (bytesRead == -1)
    {
        perror("Read error");
        return 1;
    }

    // Caesar Cipher (+1)
    for (int i = 0; i < bytesRead; i++)
    {
        buffer[i] = buffer[i] + 1;
    }

    int fd = open("vault.bin", O_WRONLY | O_CREAT | O_TRUNC, 0600);
    if (fd == -1)
    {
        perror("File error");
        return 1;
    }

    write(fd, buffer, bytesRead);

    close(fd);

    printf("Encrypted data written to vault.bin\n");
    return 0;
}