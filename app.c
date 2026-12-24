#include "app.h"
#include "queue.h"
#include "sort.h"
#include <stdlib.h>
#include <ctype.h>
#include <limits.h>
#include <errno.h>

int readSequence(struct Queue *queue, char *line)
{
    int hasNumbers = 0;

    while (*line != '\0')
    {
        while (isspace((unsigned char)*line))
        {
            line++;
        }

        if (*line == '\0')
        {
            return hasNumbers;
        }

        char *end;
        errno = 0;
        int value = strtol(line, &end, 10);

        if (errno == ERANGE || value < INT_MIN || value > INT_MAX ||
            end == line || (*end != '\0' && !isspace(*end)))
        {
            while (queue->first != NULL)
            {
                int discarded;
                pop(queue, &discarded);
            }
            return 0;
        }

        line = end;

        if (!push(queue, (int)value))
        {
            while (queue->first != NULL)
            {
                int discarded;
                pop(queue, &discarded);
            }
            return -1;
        }

        hasNumbers = 1;
    }

    return hasNumbers;
}

int sortQueue(struct Queue *queue, int choice)
{
    if (choice == 1)
    {
        selectionSort(queue);
        return 1;
    }

    if (choice == 2)
    {
        quickSort(queue);
        return 1;
    }

    return 0;
}

int checkLineLength(char *line)
{
    int length = 0;

    while (line[length] != '\0' && line[length] != '\n')
    {
        length++;
    }

    return length <= 999;
}
