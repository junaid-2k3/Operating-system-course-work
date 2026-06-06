#include <stdio.h>
#include <unistd.h>

int main() {

    printf("Before exec\n");

    // execl("/bin/ls", "ls", "-l", NULL);
    execl("/bin/date", "date", NULL);

    printf("This will not print if exec works\n");

    return 0;
}