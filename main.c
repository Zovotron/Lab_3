#include "app.h"
#include "io.h"
#include "queue.h"
#include <stdio.h>
#include <string.h>
#include <locale.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    setlocale(LC_ALL, ".UTF8");

    struct Queue queue;
    char line[1001];
    char choiceLine[10];
    char *filename = NULL;
    int repeat = 0;
    int choice;

    if (argc == 3 && strcmp(argv[1], "--file") == 0)
    {
        filename = argv[2];
    }
    else if (argc != 1)
    {
        printf("Неверные аргументы командной строки.\n");
        return 1;
    }

    do
    {
        initQueue(&queue);

        if (filename != NULL)
        {
            FILE *file = fopen(filename, "r");

            if (file == NULL)
            {
                printf("Не удалось открыть файл.\n");
                return 1;
            }

            if (fgets(line, 1001, file) == NULL)
            {
                printf("Не удалось прочитать файл.\n");
                fclose(file);
                return 1;
            }

            fclose(file);
        }
        else
        {
            printf("Введите последовательность чисел: ");

            if (fgets(line, 1001, stdin) == NULL)
            {
                return 1;
            }
        }

        if (!checkLineLength(line))
        {
            printf("Введённая строка слишком длинная.\n");
            return 1;
        }

        int result = readSequence(&queue, line);

        if (result == 0)
        {
            printf("Некорректная последовательность чисел.\n");
            freeQueue(&queue);
            return 1;
        }

        if (result == -1)
        {
            printf("Ошибка выделения памяти.\n");
            freeQueue(&queue);
            return 1;
        }

        char *sequence = queueToString(&queue);

        if (sequence == NULL)
        {
            freeQueue(&queue);
            return 1;
        }

        printf("Исходная последовательность: %s\n", sequence);
        free(sequence);

        if (!writeSequenceToFile(&queue, "input.txt"))
        {
            printf("Не удалось записать исходную последовательность в файл.\n");
            freeQueue(&queue);
            return 1;
        }

        printf("\nВыберите алгоритм сортировки:\n");
        printf("1 — Сортировка выбором\n");
        printf("2 — Быстрая сортировка\n");
        printf("Ваш выбор: ");

        if (fgets(choiceLine, 10, stdin) == NULL)
        {
            printf("Ошибка ввода.\n");
            freeQueue(&queue);
            return 1;
        }

        if ((choiceLine[0] != '1' && choiceLine[0] != '2') ||
            (choiceLine[1] != '\n' && choiceLine[1] != '\0'))
        {
            printf("Неверный выбор.\n");
            freeQueue(&queue);
            return 1;
        }

        choice = choiceLine[0] - '0';

        if (!sortQueue(&queue, choice))
        {
            printf("Ошибка сортировки.\n");
            freeQueue(&queue);
            return 1;
        }

        printf("\nОтсортированная последовательность: %s\n", sequence);
        printQueue(&queue);
        if (!writeSequenceToFile(&queue, "sorted.txt"))
        {
            printf("Не удалось записать отсортированную последовательность в файл.\n");
            freeQueue(&queue);
            return 1;
        }

        freeQueue(&queue);

        if (filename == NULL)
        {
            char answer[10];

            printf("Повторить ввод? (1 — да, 0 — нет): ");

            if (fgets(answer, 10, stdin) != NULL &&
                answer[0] == '1' && answer[1] == '\n')
            {
                repeat = 1;
            }
            else
            {
                repeat = 0;
            }
        }

    } while (repeat == 1);

    return 0;
}