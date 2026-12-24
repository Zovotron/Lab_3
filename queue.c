#include "queue.h"
#include <stdlib.h>
#include <limits.h>

void push(struct Queue *queue, int value)
{
    struct Elem *elem = (struct Elem *)malloc(sizeof(struct Elem));
    if (elem == NULL)
    {
        return 0;
    }

    elem->data = value;
    elem->next = NULL;

    if (queue->first == NULL)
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

void pop(struct Queue *queue, int *value)
{
    if (queue->first == NULL)
    {
        return 0;
    }

    struct Elem *temp = queue->first;

    *value = temp->data;
    queue->first = temp->next;

    if (queue->first == NULL)
    {
        queue->last = NULL;
    }

    free(temp);

    return 1;
}