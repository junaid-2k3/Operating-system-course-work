#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <string.h>
#include <sys/stat.h>
#include <fcntl.h>

//int sender
int main(){
    int fd;
    mkfifo("/tmp/myfifo",0662);
    char buffer[512] = {0};
    fd = open("/tmp/myfifo",O_RDONLY);
    read(fd,buffer,sizeof(buffer));
    printf("message from the sender: %s",buffer);
    unlink("/tmp/myfifo");
    close(fd);  
}