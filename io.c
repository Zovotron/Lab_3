#include "io.h"
#include "queue.h"
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

char *queueToString(struct Queue *queue)
{
    struct Queue temp = {0};
    int value;
    int count = 0;

    struct Elem *curr = queue->first;
    while (curr != NULL)
    {
        if (count == INT_MAX)
        {
            return NULL;
        }
        count++;
        curr = curr->next;
    }

    if (count > (INT_MAX - 1) / 12)
    {
        return NULL;
    }

    char *result = malloc(count * 12 + 1);

    if (result == NULL)
    {
        return NULL;
    }

    int written = 0;
    result[0] = '\0';

    while (queue->first != NULL)
    {
        pop(queue, &value);

        if (!push(&temp, value))
        {
            free(result);

            while (queue->first != NULL)
            {
                int current;
                pop(queue, &current);
            }

            while (temp.first != NULL)
            {
                int current;
                pop(&temp, &current);
            }

            return NULL;
        }

        written += sprintf(result + written, "%d ", value);
    }

    while (temp.first != NULL)
    {
        pop(&temp, &value);

        if (!push(queue, value))
        {
            free(result);

            while (queue->first != NULL)
            {
                int current;
                pop(queue, &current);
            }

            while (temp.first != NULL)
            {
                int current;
                pop(&temp, &current);
            }

            return NULL;
        }
    }

    if (written > 0)
    {
        result[written - 1] = '\0';
    }

    return result;
}

int writeSequenceToFile(struct Queue *queue, char *filename)
{
    char *sequence = queueToString(queue);

    if (sequence == NULL)
    {
        return 0;
    }

    FILE *file = fopen(filename, "w");

    if (file == NULL)
    {
        free(sequence);
        return 0;
    }

    int result = fprintf(file, "%s\n", sequence);
    free(sequence);

    int closeResult = fclose(file);

    if (result < 0 || closeResult == EOF)
    {
        return 0;
    }

    return 1;
}

int printQueue(struct Queue *queue)
{
    char *sequence = queueToString(queue);

    if (sequence == NULL)
    {
        return 0;
    }

    printf("%s\n", sequence);
    free(sequence);

    return 1;
}