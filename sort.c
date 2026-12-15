#include "sort.h"
#include "queue.h"

void selectionSort(struct Queue *queue)
{
    struct Queue result;
    struct Queue temp;
    int value;
    int min;
    int found;

    initQueue(&result);
    initQueue(&temp);

    while (!isEmpty(queue))
    {
        pop(queue, &value);
        push(&temp, value);
    }

    while (!isEmpty(&temp))
    {
        pop(&temp, &value);
        min = value;

        while (!isEmpty(&temp))
        {
            pop(&temp, &value);

            if (value < min)
            {
                push(&result, min);
                min = value;
            }
            else
            {
                push(&result, value);
            }
        }

        push(queue, min);

        while (!isEmpty(&result))
        {
            pop(&result, &value);
            push(&temp, value);
        }
    }
}

void quickSort(struct Queue *queue)
{
    struct Queue less;
    struct Queue equal;
    struct Queue greater;
    int pivot;
    int value;

    if (isEmpty(queue))
    {
        return;
    }

    pop(queue, &pivot);

    if (isEmpty(queue))
    {
        push(queue, pivot);
        return;
    }

    initQueue(&less);
    initQueue(&equal);
    initQueue(&greater);

    push(&equal, pivot);

    while (!isEmpty(queue))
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

    while (!isEmpty(&less))
    {
        pop(&less, &value);
        push(queue, value);
    }

    while (!isEmpty(&equal))
    {
        pop(&equal, &value);
        push(queue, value);
    }

    while (!isEmpty(&greater))
    {
        pop(&greater, &value);
        push(queue, value);
    }
}