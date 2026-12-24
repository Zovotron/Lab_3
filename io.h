struct Queue;

char *queueToString(struct Queue *queue);
int writeSequenceToFile(struct Queue *queue, char *filename);
int printQueue(struct Queue *queue);