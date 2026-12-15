struct Queue;

char *queueToString(struct Queue *queue);
int writeSequenceToFile(struct Queue *queue, char *filename);
void printQueue(struct Queue *queue);