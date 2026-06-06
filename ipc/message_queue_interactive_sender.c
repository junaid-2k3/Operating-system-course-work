// sender code :
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h> // for ftok()
#include <sys/types.h>
#include <sys/msg.h> // for msgget(), msgsnd(), msgctl()
    struct msgbuf
{
    long mtype;
    char msgtxt[200];
};
int main(void)
{
    struct msgbuf msg; // variable to hold the message data that will be sent to the message queue
    int msgid;// variable to hold the message queue identifier
    key_t key;
    // Step 1: Generate a unique key from a file name and a character
    if ((key = ftok("message_queue_interactive_sender.c", 'b')) == -1)
    {
        perror("key");
        exit(1);
    }
    // Step 2: Create the message queue
    if ((msgid = msgget(key, 0644 | IPC_CREAT)) == -1)
    {
        perror("msgget");
        exit(1);
    }
    printf("Message ID: %d\n", msgid);
    printf("Enter a text: ");
    msg.mtype = 1; // Set message type to 1
    // Step 3 & 4: Read user input and send to queue
    while (fgets(msg.msgtxt, 25, stdin))
    {
        if (msgsnd(msgid, &msg, sizeof(msg.msgtxt), 0) == -1)
        {
            perror("msgsnd");
            exit(1);
        }
    }
    // Step 5: Delete the queue when done
    if (msgctl(msgid, IPC_RMID, NULL) == -1)
    {
        perror("msgctl");
        exit(1);
    }
    return 0;
}
