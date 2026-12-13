#include "sort.h"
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

void quickSort(int array[], int left, int right)
{
    int i = left;
    int j = right;
    int pivot = array[left + (right - left) / 2];

    while (i <= j)
    {
        while (array[i] < pivot)
        {
            i++;
        }

        while (array[j] > pivot)
        {
            j--;
        }

        if (i <= j)
        {
            int temp = array[i];
            array[i] = array[j];
            array[j] = temp;

            i++;
            j--;
        }
    }

    if (left < j)
    {
        quickSort(array, left, j);
    }

    if (i < right)
    {
        quickSort(array, i, right);
    }
}