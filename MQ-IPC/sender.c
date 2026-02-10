#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mqueue.h>
#include "common.h"

int main() {
    mqd_t mq;
    struct mq_attr attr;

    attr.mq_flags = 0;
    attr.mq_maxmsg = 10;
    attr.mq_msgsize = 256;
    attr.mq_curmsgs = 0;

    mq = mq_open(QUEUE_NAME, O_CREAT | O_WRONLY, 0644, &attr);
    if(mq == (mqd_t)-1) {
        perror("mq_open");
        exit(1);
    }

    char buffer[256] = "Hello from sender!";
    mq_send(mq, buffer, strlen(buffer)+1, 0);

    printf("Sender: Message sent.\n");
    mq_close(mq);
    return 0;
}
