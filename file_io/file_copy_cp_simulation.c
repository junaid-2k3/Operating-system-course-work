#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>
// program that mimics the basic functionality of the Linux cp command.
int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        printf("Usage: %s <source> <destination>\n", argv[0]);
        return 1;
    }

    int fd_src = open(argv[1], O_RDONLY);
    if (fd_src == -1)
    {
        perror("Error opening source file");
        return 1;
    }

    int fd_dest = open(argv[2], O_WRONLY | O_CREAT, 0644);
    if (fd_dest == -1)
    {
        perror("Error opening destination file");
        close(fd_src);
        return 1;
    }

    char buffer[1024];
    ssize_t bytesRead;

    while ((bytesRead = read(fd_src, buffer, sizeof(buffer))) > 0)
    {
        write(fd_dest, buffer, bytesRead);
    }

    close(fd_src);
    close(fd_dest);

    printf("File copied successfully\n");
    return 0;
}