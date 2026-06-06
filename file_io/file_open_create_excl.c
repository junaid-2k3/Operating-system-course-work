#include <fcntl.h>      // for open() and file flags
#include <stdio.h>      // for printf()
#include <sys/stat.h>   // for file permission constants
#include <sys/types.h>  // for system data types
#include <unistd.h>     // for close()

int main(int argc, char* argv[])  // char* argv[] is an array of strings representing command line arguments
{
    // Check if filename is provided
    if (argc < 2)
    {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    // Get file path from command line argument
    char *path = argv[1];

    /*
        open() system call:
        - path: file name
        - flags:
            O_WRONLY -> open for writing only
            O_CREAT  -> create file if it doesn't exist
            O_EXCL   -> fail if file already exists
        - mode:
            0644 -> file permissions (rw-r--r--)
    */
    int fd = open(path, O_WRONLY | O_CREAT | O_EXCL, 0644);

    // Check if file creation failed
    if (fd == -1)
    {
        printf("Error: File not created (may already exist or permission issue)\n");
        return 1;
    }

    printf("File created successfully!\n");

    // Always close file descriptor after use
    close(fd);

    return 0;
}