#include "queue.h"
#include "app.h"
#include "sort.h"
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <limits.h>
#include <errno.h>

int checkArguments(int argc, char *argv[], char **filename)
{
    if (argc == 1)
    {
        return 0;
    }

    if (argc == 3 && strcmp(argv[1], "--file") == 0)
    {
        *filename = argv[2];
        return 1;
    }

    return -1;
}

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
        long value = strtol(line, &end, 10);

        if (errno == ERANGE)
        {
            freeQueue(queue);
            return 0;
        }
        if (value < INT_MIN || value > INT_MAX)
        {
            freeQueue(queue);
            return 0;
        }
        if (end == line)
        {
            freeQueue(queue);
            return 0;
        }
        if (*end != '\0' && !isspace((unsigned char)*end))
        {
            freeQueue(queue);
            return 0;
        }

        line = end;
        if (!push(queue, (int)value))
        {
            freeQueue(queue);
            return -1;
        }
        hasNumbers = 1;
    }
    return hasNumbers;
}

int countQueue(struct Queue *queue)
{
    struct Elem *current = queue->first;
    int count = 0;

    while (current != NULL)
    {
        count++;
        current = current->next;
    }

    return count;
}

void sortQueue(struct Queue *queue, int choice)
{
    int length = countQueue(queue);

    if (length == 0)
    {
        return;
    }

    if (choice == 1)
    {
        selectionSort(queue);
    }
    else
    {
        quickSort(queue, 0, length - 1);
    }
}

int checkLineLength(char *line)
{
    int length = 0;

    while (line[length] != '\0' && line[length] != '\n')
    {
        length++;
    }

    if (length > 0 && line[length - 1] == '\r')
    {
        length--;
    }

    return length <= 999;
}