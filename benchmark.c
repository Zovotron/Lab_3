#include "benchmark.h"
#include "queue.h"
#include "sort.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void runBenchmark(void)
{
    int sizes[] = {1000, 5000, 10000, 20000, 30000, 50000};
    int count = 6;

    srand(time(NULL));

    printf("Size\tSelection Sort\tQuick Sort\n");

    for (int i = 0; i < count; i++)
    {
        int length = sizes[i];

        struct Queue selectionQueue;
        initQueue(&selectionQueue);

        int *quickArray = malloc(length * sizeof(int));

        if (quickArray == NULL)
        {
            printf("Memory allocation error\n");
            return;
        }

        int allocationError = 0;

        for (int j = 0; j < length; j++)
        {
            int value = rand() % 10000;

            if (!push(&selectionQueue, value))
            {
                allocationError = 1;
                break;
            }

            quickArray[j] = value;
        }

        if (allocationError)
        {
            printf("Memory allocation error\n");
            freeQueue(&selectionQueue);
            free(quickArray);
            return;
        }

        clock_t start = clock();

        selectionSort(&selectionQueue);

        clock_t end = clock();

        double selectionTime =
            (double)(end - start) / CLOCKS_PER_SEC;

        start = clock();

        quickSort(quickArray, 0, length - 1);

        end = clock();

        double quickTime =
            (double)(end - start) / CLOCKS_PER_SEC;

        printf("%d\t%.6f\t%.6f\n",
               length, selectionTime, quickTime);

        freeQueue(&selectionQueue);
        free(quickArray);
    }
}