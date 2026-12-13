#include "queue.h"
#include <stdlib.h>

void initQueue(struct Queue *queue)
{
    queue->first = NULL;
    queue->last = NULL;
}

int isEmpty(struct Queue *queue)
{
    return queue->first == NULL;
}

int push(struct Queue *queue, int value)
{
    struct Elem *elem = malloc(sizeof(struct Elem));

    if (elem == NULL)
    {
        return 0;
    }

    elem->data = value;
    elem->next = NULL;

    if (queue->first == NULL)
    {
        queue->first = elem;
        queue->last = elem;
    }
    else
    {
        queue->last->next = elem;
        queue->last = elem;
    }

    return 1;
}

void pop(struct Queue *queue)
{
    if (isEmpty(queue))
    {
        return;
    }

    struct Elem *temp = queue->first;
    queue->first = queue->first->next;
    free(temp);

    if (isEmpty(queue))
    {
        queue->last = NULL;
    }
}

int front(struct Queue *queue)
{
    if (isEmpty(queue))
    {
        return -1;
    }

    return queue->first->data;
}

void freeQueue(struct Queue *queue)
{
    while (!isEmpty(queue))
    {
        struct Elem *temp = queue->first;
        queue->first = queue->first->next;
        free(temp);
    }
    queue->last = NULL;
}