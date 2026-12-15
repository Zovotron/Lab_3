#include "benchmark.h"
#include "queue.h"
#include "sort.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void runBenchmark(void)
{
    int lengths[] = {1000, 5000, 10000, 20000, 30000, 50000};

    srand((unsigned int)time(NULL));

    printf("Elements\tSelection Sort\tQuick Sort\n");

    for (int i = 0; i < 6; i++)
    {
        struct Queue selectionQueue;
        struct Queue quickQueue;

        initQueue(&selectionQueue);
        initQueue(&quickQueue);

        int allocationError = 0;

        for (int j = 0; j < lengths[i]; j++)
        {
            int value = rand() % 10000;

            if (!push(&selectionQueue, value) ||
                !push(&quickQueue, value))
            {
                allocationError = 1;
                break;
            }
        }

        if (allocationError)
        {
            printf("Memory allocation error\n");
            freeQueue(&selectionQueue);
            freeQueue(&quickQueue);
            return;
        }

        clock_t start = clock();
        selectionSort(&selectionQueue);
        clock_t end = clock();

        double selectionTime =
            (double)(end - start) / CLOCKS_PER_SEC;

        start = clock();
        quickSort(&quickQueue);
        end = clock();

        double quickTime =
            (double)(end - start) / CLOCKS_PER_SEC;

        printf("%d\t\t%.6f\t\t%.6f\n",
               lengths[i], selectionTime, quickTime);

        freeQueue(&selectionQueue);
        freeQueue(&quickQueue);
    }
}