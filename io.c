#include "io.h"
#include "queue.h"
#include <stdio.h>

int writeSequenceToFile(struct Queue *queue, char *filename)
{
    struct Elem *current = queue->first;
    FILE *file = fopen(filename, "w");

    if (file == NULL)
    {
        return 0;
    }

    while (current != NULL)
    {
        if (fprintf(file, "%d ", current->data) < 0)
        {
            fclose(file);
            return 0;
        }

        current = current->next;
    }

    if (fclose(file) == EOF)
    {
        return 0;
    }

    return 1;
}

void printQueue(struct Queue *queue)
{
    struct Elem *current = queue->first;

    while (current != NULL)
    {
        printf("%d ", current->data);
        current = current->next;
    }

    printf("\n");
}