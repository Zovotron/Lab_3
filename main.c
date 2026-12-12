#include "app.h"
#include "io.h"
#include "sort.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[])
{
    struct Queue queue;
    char line[1000];
    initQueue(&queue);

    if (argc == 3 && strcmp(argv[1], "--file") == 0)
    {
        FILE *file = fopen(argv[2], "r");

        if (file == NULL)
        {
            printf("Cannot open file\n");
            freeQueue(&queue);
            return 1;
        }

        if (fgets(line, 1000, file) == NULL)
        {
            printf("Cannot read file\n");
            fclose(file);
            freeQueue(&queue);
            return 1;
        }

        fclose(file);
    }
    else
    {
        printf("Enter sequence: ");
        fgets(line, 1000, stdin);
    }

    readSequence(&queue, line);
    printf("Original sequence: ");
    printQueue(&queue);
    writeSequenceToFile(&queue, "input.txt");
    int length = countQueue(&queue);

    if (length == 0)
    {
        printf("Sequence is empty\n");
        freeQueue(&queue);
        return 1;
    }

    int choice = 0;
    if (choice == 1)
    {
        selectionSort(&queue);
        writeSequenceToFile(&queue, "sorted.txt");
        printf("Sorted sequence: ");
        printQueue(&queue);
    }
    else
    {
        quickSort(&queue, 0, length - 1);
        writeSequenceToFile(&queue, "sorted.txt");
        printf("Sorted sequence: ");
        printQueue(&queue);
    }
    
    freeQueue(&queue);
    return 0;
}