struct Queue;
struct Elem;

void selectionSort(struct Queue *queue);
void quickSort(struct Queue *queue, int left, int right);
struct Elem *getNodeAt(struct Queue *queue, int index);