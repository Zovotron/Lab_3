#include "sort.h"
#include "queue.h"
#include <stddef.h>

int selectionSort(struct Queue *queue)
{
    struct Queue temp = {0};

    int remaining = queueLength(queue);
    int value;
    int min;
    int minFound;
    int removed;

    while (remaining > 0)
    {
        minFound = 0;

        for (int i = 0; i < remaining; i++)
        {
            pop(queue, &value);

            if (!minFound || value < min)
            {
                min = value;
                minFound = 1;
            }

            push(queue, value);
        }

        removed = 0;

        for (int i = 0; i < remaining; i++)
        {
            pop(queue, &value);

            if (!removed && value == min)
            {
                push(&temp, value);
                removed = 1;
            }
            else
            {
                push(queue, value);
            }
        }

        remaining--;
    }

    while (temp.first != NULL)
    {
        pop(&temp, &value);
        push(queue, value);
    }

    return 1;
}

int quickSort(struct Queue *queue)
{
    struct Queue less = {0};
    struct Queue equal = {0};
    struct Queue greater = {0};

    int pivot;
    int value;

    if (queue->first == NULL)
    {
        return 1;
    }

    pop(queue, &pivot);

    if (queue->first == NULL)
    {
        push(queue, pivot);
        return 1;
    }

    push(&equal, pivot);

    while (queue->first != NULL)
    {
        pop(queue, &value);

        if (value < pivot)
        {
            push(&less, value);
        }
        else if (value > pivot)
        {
            push(&greater, value);
        }
        else
        {
            push(&equal, value);
        }
    }

    quickSort(&less);
    quickSort(&greater);

    while (less.first != NULL)
    {
        pop(&less, &value);
        push(queue, value);
    }

    while (equal.first != NULL)
    {
        pop(&equal, &value);
        push(queue, value);
    }

    while (greater.first != NULL)
    {
        pop(&greater, &value);
        push(queue, value);
    }

    return 1;
}