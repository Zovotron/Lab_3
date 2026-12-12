#include <stddef.h>

struct Elem
{
    int data;
    struct Elem *next;
};

struct Queue
{
    struct Elem *first;
    struct Elem *last;
};

void initQueue(struct Queue *queue);
void push(struct Queue *queue, int value);
void pop(struct Queue *queue);
int front(struct Queue *queue);
int isEmpty(struct Queue *queue);
void freeQueue(struct Queue *queue);