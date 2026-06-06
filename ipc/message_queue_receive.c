#include <stdio.h>
#include <sys/ipc.h>
#include <sys/msg.h>

struct msg_buffer {
    long msg_type;
    char msg_text[100];
};

int main() {

    struct msg_buffer message;

    key_t key = ftok("message_queue_send.c", 'A');

    int msgid = msgget(key, 0666 | IPC_CREAT);

    msgrcv(msgid,
           &message,
           sizeof(message.msg_text),
           1,
           0);

    printf("Message received: %s\n",
           message.msg_text);

    return 0;
    msgctl(msgid, IPC_RMID, NULL);
}