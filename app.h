#include "queue.h"

int readSequence(struct Queue *queue, char *line);
int countQueue(struct Queue *queue);
void sortQueue(struct Queue *queue, int choice);
int checkArguments(int argc, char *argv[], char **filename);
int checkLineLength(char *line);