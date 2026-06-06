#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/types.h>
#include <sys/msg.h>

struct msgbuf {
    long mtype;
    char msgtxt[200];
};

int main(void) {
    struct msgbuf msg;
    int msgid;
    key_t key;

    if ((key = ftok("message_queue_server_client_server.c", 'b')) == -1) {
        perror("key");
        exit(1);
    }

    if ((msgid = msgget(key, 0644 | IPC_CREAT)) == -1) {
        perror("msgget");
        exit(1);
    }

    msg.mtype = 1;
    strcpy(msg.msgtxt, "Hello");

    if (msgsnd(msgid, &msg, sizeof(msg), 0) == -1) {
        perror("msgsnd");
        exit(1);
    }

    if (msgrcv(msgid, &msg, sizeof(msg), 2, 0) == -1) {
        perror("msgrcv");
        exit(1);
    }

    printf("Server received: %s\n", msg.msgtxt);

    if (msgctl(msgid, IPC_RMID, NULL) == -1) {
        perror("msgctl");
        exit(1);
    }

    return 0;
}
