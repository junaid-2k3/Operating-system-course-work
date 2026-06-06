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
    char buff[]="hello world";
    fd = open("/tmp/myfifo",O_WRONLY);
    write(fd,buff,strlen(buff));
    close(fd);  
}