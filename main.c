#include "queue.h"
#include <stdio.h>

int main(void)
{
    struct Queue queue;
    initQueue(&queue);
    push(&queue, 10);
    push(&queue, 20);
    push(&queue, 30);
    printf("%d\n", front(&queue));
    pop(&queue);
    printf("%d\n", front(&queue));
    freeQueue(&queue);
    return 0;
}