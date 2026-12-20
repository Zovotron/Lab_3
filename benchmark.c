#include "benchmark.h"
#include "queue.h"
#include "sort.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void runBenchmark(void)
{
    int lengths[] = {1000, 2000, 3000, 4000, 5000, 10000};

    srand((unsigned int)time(NULL));

    printf("Количество элементов\tСортировка выбором\tБыстрая сортировка\n");

    for (int i = 0; i < 6; i++)
    {
        struct Queue selectionQueue = {0};
        struct Queue quickQueue = {0};
        int allocationError = 0;

        for (int j = 0; j < lengths[i]; j++)
        {
            int value = rand() % 10000;

            if (!push(&selectionQueue, value))
            {
                allocationError = 1;
                break;
            }

            if (!push(&quickQueue, value))
            {
                allocationError = 1;
                break;
            }
        }

        if (allocationError)
        {
            printf("Ошибка выделения памяти.\n");

            while (selectionQueue.first != NULL)
            {
                int value;
                pop(&selectionQueue, &value);
            }

            while (quickQueue.first != NULL)
            {
                int value;
                pop(&quickQueue, &value);
            }

            return;
        }

        clock_t start = clock();
        int selectionResult = selectionSort(&selectionQueue);
        clock_t end = clock();

        double selectionTime = (double)(end - start) / CLOCKS_PER_SEC;

        if (!selectionResult)
        {
            printf("Ошибка сортировки выбором.\n");
            while (selectionQueue.first != NULL)
            {
                int value;
                pop(&selectionQueue, &value);
            }
            while (quickQueue.first != NULL)
            {
                int value;
                pop(&quickQueue, &value);
            }
            return;
        }

        start = clock();
        int quickResult = quickSort(&quickQueue);
        end = clock();

        double quickTime = (double)(end - start) / CLOCKS_PER_SEC;

        if (!quickResult)
        {
            printf("Ошибка быстрой сортировки.\n");
            while (selectionQueue.first != NULL)
            {
                int value;
                pop(&selectionQueue, &value);
            }
            while (quickQueue.first != NULL)
            {
                int value;
                pop(&quickQueue, &value);
            }
            return;
        }

        printf("%d\t\t%.6f\t\t%.6f\n",
               lengths[i], selectionTime, quickTime);

        while (selectionQueue.first != NULL)
        {
            int value;
            pop(&selectionQueue, &value);
        }

        while (quickQueue.first != NULL)
        {
            int value;
            pop(&quickQueue, &value);
        }
    }
}