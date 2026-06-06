
// receiver code :
#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/types.h>
#include <sys/msg.h>
    struct msgbuf
{
    long mtype;
    char msgtxt[200];
};
int main(void)
{
    struct msgbuf msg;
    int msgid;
    key_t key;
    // Step 1: Generate the SAME key (same file, same character)
    if ((key = ftok("message_queue_interactive_sender.c", 'b')) == -1)
    {
        perror("key");
        exit(1);
    }
    // Step 2: Open the EXISTING queue (no IPC_CREAT here)
    if ((msgid = msgget(key, 0644)) == -1)
    {
        perror("msgid");
        exit(1);
    } // Step 3 & 4: Wait forever and print received messages
    for (;;)
    {
        if (msgrcv(msgid, &msg, sizeof(msg.msgtxt), 1, 0) == -1)
        {
            perror("msgrcv");
            exit(1);
        }
        printf("Received: %s\n", msg.msgtxt);
    }
    return 0;
}`