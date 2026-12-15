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

    if (isEmpty(queue))
    {
        queue->first = elem;
    }
    else
    {
        queue->last->next = elem;
    }

    queue->last = elem;

    return 1;
}

int pop(struct Queue *queue, int *value)
{
    if (isEmpty(queue))
    {
        return 0;
    }

    struct Elem *temp = queue->first;

    *value = temp->data;
    queue->first = temp->next;

    free(temp);

    if (isEmpty(queue))
    {
        queue->last = NULL;
    }

    return 1;
}

void freeQueue(struct Queue *queue)
{
    int value;

    while (!isEmpty(queue))
    {
        pop(queue, &value);
    }
}