#include "sort.h"
#include "app.h"
#include "queue.h"

void selectionSort(struct Queue *queue)
{
    struct Elem *current = queue->first;

    while (current != NULL)
    {
        struct Elem *min = current;
        struct Elem *next = current->next;

        while (next != NULL)
        {
            if (next->data < min->data)
            {
                min = next;
            }

            next = next->next;
        }

        int temp = current->data;
        current->data = min->data;
        min->data = temp;

        current = current->next;
    }
}

void quickSort(struct Queue *queue, int left, int right)
{
    int i = left;
    int j = right;

    if (left >= right)
    {
        return;
    }

    int middle = (left + right) / 2;
    int pivot = getNodeAt(queue, middle)->data;

    while (i <= j)
    {
        while (getNodeAt(queue, i)->data < pivot)
        {
            i++;
        }
        while (getNodeAt(queue, j)->data > pivot)
        {
            j--;
        }

        if (i <= j)
        {
            struct Elem *leftNode = getNodeAt(queue, i);
            struct Elem *rightNode = getNodeAt(queue, j);

            int temp = leftNode->data;
            leftNode->data = rightNode->data;
            rightNode->data = temp;

            i++;
            j--;
        }
    }

    if (left < j)
    {
        quickSort(queue, left, j);
    }

    if (i < right)
    {
        quickSort(queue, i, right);
    }
}

struct Elem *getNodeAt(struct Queue *queue, int index)
{
    struct Elem *current = queue->first;
    int i = 0;
    int lentgh = countQueue(queue);

    if (index < 0 || index >= lentgh)
    {
        return NULL;
    }

    while (current != NULL)
    {
        if (i == index)
        {
            return current;
        }

        i++;
        current = current->next;
    }

    return NULL;
}