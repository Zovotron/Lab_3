#include "io.h"
#include <stdio.h>

void writeSequenceToFile(struct Queue *queue, char *filename)
{
    struct Elem *current = queue->first;
    FILE *file = fopen(filename, "w");

    if (file == NULL)
    {
        printf("Error opening file\n");
        return;
    }

    while (current != NULL)
    {
        fprintf(file, "%d ", current->data);
        current = current->next;
    }
    if (fclose(file) == EOF)
    {
        printf("Error closing file\n");
        return;
    }
}