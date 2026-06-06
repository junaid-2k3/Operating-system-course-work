#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/msg.h>

struct msg_buffer {
    long msg_type;
    char msg_text[100];
};

int main() {

    struct msg_buffer message;

    // Generate unique key
    key_t key = ftok("message_queue_send.c", 'A');

    if(key == -1) {
        perror("ftok");
        return 1;
    }

    // Create/get message queue
    int msgid = msgget(key, 0666 | IPC_CREAT);

    if(msgid == -1) {
        perror("msgget");
        return 1;
    }

    // Message type
    message.msg_type = 1;

    // Message content
    strcpy(message.msg_text, "sending a message");

    // Send message
    if(msgsnd(msgid,
              &message,
              sizeof(message.msg_text),
              0) == -1)
    {
        perror("msgsnd");
        return 1;
    }

    printf("Message sent successfully\n");

    return 0;
}