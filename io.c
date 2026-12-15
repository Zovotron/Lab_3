#include "io.h"
#include "queue.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *queueToString(struct Queue *queue)
{
    struct Queue temp;
    int value;
    int length = 1;
    int written = 0;
    char buffer[32];

    initQueue(&temp);

    while (!isEmpty(queue))
    {
        pop(queue, &value);
        push(&temp, value);

        int count = sprintf(buffer, "%d ", value);
        length += count;
    }

    char *result = malloc(length);

    if (result == NULL)
    {
        while (!isEmpty(&temp))
        {
            pop(&temp, &value);
            push(queue, value);
        }

        return NULL;
    }

    result[0] = '\0';

    while (!isEmpty(&temp))
    {
        pop(&temp, &value);
        push(queue, value);

        written += sprintf(result + written, "%d ", value);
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

    if (result < 0 || fclose(file) == EOF)
    {
        return 0;
    }

    return 1;
}

void printQueue(struct Queue *queue)
{
    char *sequence = queueToString(queue);

    if (sequence == NULL)
    {
        printf("Memory allocation error\n");
        return;
    }

    printf("%s\n", sequence);
    free(sequence);
}