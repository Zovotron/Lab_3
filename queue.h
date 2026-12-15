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
int isEmpty(struct Queue *queue);
int push(struct Queue *queue, int value);
int pop(struct Queue *queue, int *value);
void freeQueue(struct Queue *queue);