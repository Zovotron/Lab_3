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

int push(struct Queue *queue, int value);
int pop(struct Queue *queue, int *value);
int queueLength(struct Queue *queue);