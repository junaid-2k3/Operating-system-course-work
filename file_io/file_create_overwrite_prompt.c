#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    int fd = open(argv[1], O_WRONLY | O_CREAT | O_EXCL, 0644);

    if (fd == -1)
    {
        char choice;
        printf("File exists. Overwrite? (y/n): ");
        scanf(" %c", &choice);

        if (choice == 'y')
        {
            fd = open(argv[1], O_WRONLY | O_CREAT | O_TRUNC, 0644);
            if (fd == -1)
            {
                perror("Error reopening file");
                return 1;
            }
        }
        else
        {
            printf("Operation cancelled\n");
            return 0;
        }
    }

    write(fd, "Hello World\n", 12);

    close(fd);
    return 0;
}