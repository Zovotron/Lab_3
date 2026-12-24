#include "sort.h"
#include "queue.h"
#include <stddef.h>

void selectionSort(struct Queue *queue)
{
    struct Queue sorted = {0};
    struct Queue temp = {0};
    int minVal, curr;

    while (pop(queue, &minVal))
    {
        while (pop(queue, &curr))
        {
            if (curr < minVal)
            {
                push(&temp, minVal);
                minVal = curr;
            }
            else
            {
                push(&temp, curr);
            }
        }
        push(&sorted, minVal);

        while (pop(&temp, &curr))
        {
            push(queue, curr);
        }
    }
    while (pop(&sorted, &curr))
    {
        push(queue, curr);
    }
}

void quickSort(struct Queue *queue)
{
    if (queue->first == NULL || queue->first == queue->last)
    {
        return;
    }

    struct Queue less = {NULL, NULL};
    struct Queue equal = {NULL, NULL};
    struct Queue greater = {NULL, NULL};

    int pivot, curr;
    pop(queue, &pivot);
    push(&equal, pivot);

    while (pop(queue, &curr))
    {
        if (curr < pivot)
        {
            push(&less, curr);
        }
        else if (curr > pivot)
        {
            push(&greater, curr);
        }
        else
        {
            push(&equal, curr);
        }
    }

    quickSort(&less);
    quickSort(&greater);

    while (pop(&less, &curr))
    {
        push(queue, curr);
    }
    while (pop(&equal, &curr))
    {
        push(queue, curr);
    }
    while (pop(&greater, &curr))
    {
        push(queue, curr);
    }
}