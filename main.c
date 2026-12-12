#include "app.h"
#include <stdio.h>
#include "io.h"

int main(void)
{
    struct Queue queue;
    char line[1000];

    initQueue(&queue);
    printf("Введите последовательность чисел: ");
    fgets(line, 1000, stdin);
    readSequence(&queue, line);
    writeSequenceToFile(&queue, "input.txt");
    
    while (!isEmpty(&queue))
    {
        printf("%d ", front(&queue));
        pop(&queue);
    }
    freeQueue(&queue);

    return 0;
}