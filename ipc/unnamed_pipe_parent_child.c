//pipes are treated as files in linux 
//they use read() and write() system calls for communication between processes
// pipe(int fd[2]) creates a pipe and returns two file descriptors in the fd array: fd[0] for reading and fd[1] for writing
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <string.h>

int main(){
    int fd[2]; // file descriptors for the pipe
    pipe(fd); // create a pipe and get file descriptors
    // parents writes and child reads it .
    pid_t pid = fork();
  if(pid > 0 ){
    //its a parent , parent writes to the pipe
    // its good practice to close the other side of the pipe closed 
    close(fd[0]);
    char buff[]="hello world";
    int string_l  = strlen(buff);
    write(fd[1],buff,string_l);
    close(fd[1]);
}
if(pid ==0){
    close(fd[1]);
    char buffer[100];
    read(fd[0],buffer,100);
    printf("Child received: %s\n", buffer);
}

}