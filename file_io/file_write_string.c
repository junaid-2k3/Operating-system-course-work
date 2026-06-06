#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
int main(){
int fd =  open("file.txt",O_WRONLY,O_APPEND);
printf("file descripter : %d",fd);
char *mytext ="hello world this a c string";
int length = strlen(mytext);
write(fd,mytext,length);
close(fd);
}