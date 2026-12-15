#include "app.h"
#include "io.h"
#include "queue.h"
#include <stdio.h>
#include <string.h>
#include <time.h>

int main(int argc, char *argv[])
{
    struct Queue queue;
    char line[1001];
    char choiceLine[10];
    char *filename = NULL;
    int repeat = 0;
    int choice;

    if (argc == 3 && strcmp(argv[1], "--file") == 0)
    {
        filename = argv[2];
    }
    else if (argc != 1)
    {
        printf("Invalid arguments\n");
        return 1;
    }

    do
    {
        initQueue(&queue);

        if (filename != NULL)
        {
            FILE *file = fopen(filename, "r");

            if (file == NULL)
            {
                printf("Cannot open file\n");
                return 1;
            }

            if (fgets(line, 1001, file) == NULL)
            {
                printf("Cannot read file\n");
                fclose(file);
                return 1;
            }

            fclose(file);
        }
        else
        {
            printf("Enter sequence: ");

            if (fgets(line, 1001, stdin) == NULL)
            {
                return 1;
            }
        }

        if (!checkLineLength(line))
        {
            printf("Input line is too long\n");
            return 1;
        }

        int result = readSequence(&queue, line);

        if (result == 0)
        {
            printf("Invalid sequence\n");
            freeQueue(&queue);
            return 1;
        }

        if (result == -1)
        {
            printf("Memory allocation error\n");
            freeQueue(&queue);
            return 1;
        }

        char *sequence = queueToString(&queue);

        if (sequence == NULL)
        {
            freeQueue(&queue);
            return 1;
        }

        printf("Original sequence: %s\n", sequence);
        free(sequence);

        if (!writeSequenceToFile(&queue, "input.txt"))
        {
            printf("Error writing original sequence\n");
            freeQueue(&queue);
            return 1;
        }

        printf("\nChoose sorting algorithm:\n");
        printf("1 - Selection Sort\n");
        printf("2 - Quick Sort\n");
        printf("Your choice: ");

        if (fgets(choiceLine, 10, stdin) == NULL)
        {
            freeQueue(&queue);
            return 1;
        }

        if ((choiceLine[0] != '1' && choiceLine[0] != '2') ||
            (choiceLine[1] != '\n' && choiceLine[1] != '\0'))
        {
            printf("Invalid choice\n");
            freeQueue(&queue);
            return 1;
        }

        choice = choiceLine[0] - '0';

        clock_t start = clock();

        if (!sortQueue(&queue, choice))
        {
            freeQueue(&queue);
            return 1;
        }

        clock_t end = clock();

        printf("\nSorted sequence: ");
        printQueue(&queue);
        printf("Sorting time: %.6f seconds\n",
               (double)(end - start) / CLOCKS_PER_SEC);

        if (!writeSequenceToFile(&queue, "sorted.txt"))
        {
            printf("Error writing sorted sequence\n");
            freeQueue(&queue);
            return 1;
        }

        freeQueue(&queue);

        if (filename == NULL)
        {
            char answer[10];

            printf("Repeat? (1 - yes, 0 - no): ");

            if (fgets(answer, 10, stdin) != NULL &&
                answer[0] == '1' && answer[1] == '\n')
            {
                repeat = 1;
            }
            else
            {
                repeat = 0;
            }
        }

    } while (repeat == 1);

    return 0;
}