#include<stdio.h>
#include<stdlib.h>
#include<sys/stat.h>
#include<fcntl.h>
#include<unistd.h>

int main(int argc, char *argv[]) // for taking file as command line argument 
{
    char* path = argv[1];
    int fd = open(path, O_RDONLY);
    if(fd < 0)
    {
        perror("open failed"); //  error opeoning file 
        return 1;

    }
    char buffer[100];
    ssize_t bytesRead = read(fd, buffer, sizeof(buffer) - 1);
}