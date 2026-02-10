#include <stdio.h>
#include <stdlib.h>
#include <mqueue.h>
#include "common.h"

int main() {
    mqd_t mq;
    char buffer[256];

    mq = mq_open(QUEUE_NAME, O_RDONLY);
    if(mq == (mqd_t)-1) {
        perror("mq_open");
        exit(1);
    }

    mq_receive(mq, buffer, 256, NULL);
    printf("Receiver: Message received: %s\n", buffer);

    mq_close(mq);
    mq_unlink(QUEUE_NAME);
    return 0;
}
