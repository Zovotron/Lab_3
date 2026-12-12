#include "app.h"
#include <stdio.h>

int main(void)
{
    struct Queue queue;
    initQueue(&queue);
    char line[] = "10 20 30 40 50";
    readSequence(&queue, line);
    while(!isEmpty(&queue))
    {
        printf("%d ", front(&queue));
        pop(&queue);
    }
    freeQueue(&queue);
    return 0;
}