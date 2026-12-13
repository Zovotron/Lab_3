#include "app.h"
#include "io.h"
#include "queue.h"
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    struct Queue queue;
    char line[1001];

    char *filename = NULL;
    int argumentResult = checkArguments(argc, argv, &filename);

    if (argumentResult == -1)
    {
        printf("Invalid arguments\n");
        return 1;
    }

    int repeat = 0;

    do
    {
        initQueue(&queue);

        if (argumentResult == 1)
        {
            FILE *file = fopen(filename, "r");

            if (file == NULL)
            {
                printf("Cannot open file\n");
                freeQueue(&queue);
                return 1;
            }

            if (fgets(line, 1001, file) == NULL)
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

            if (fgets(line, 1001, stdin) == NULL)
            {
                printf("Cannot read stdin\n");
                freeQueue(&queue);
                return 1;
            }
        }

        if (!checkLineLength(line))
        {
            printf("Input line is too long\n");
            freeQueue(&queue);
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

        printf("Original sequence: ");
        printQueue(&queue);
        if (!writeSequenceToFile(&queue, "input.txt"))
        {
            printf("Error writing original sequence\n");
            freeQueue(&queue);
            return 1;
        }

        sortQueue(&queue, 1);

        printf("Sorted sequence: ");
        printQueue(&queue);
        if (!writeSequenceToFile(&queue, "input.txt"))
        {
            printf("Error writing original sequence\n");
            freeQueue(&queue);
            return 1;
        }
        freeQueue(&queue);

        if (argumentResult == 0)
        {
            char answer[10];

            printf("Repeat? (1 - yes, 0 - no): ");

            if (fgets(answer, 10, stdin) == NULL)
            {
                repeat = 0;
            }
            else if (answer[0] == '1' && (answer[1] == '\n' || answer[1] == '\0'))
            {
                repeat = 1;
            }
            else if (answer[0] == '0' && (answer[1] == '\n' || answer[1] == '\0'))
            {
                repeat = 0;
            }
            else
            {
                repeat = 0;
            }
        }

    } while (argumentResult == 0 && repeat == 1);

    return 0;
}
