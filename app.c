#include "app.h"
#include <stdlib.h>
#include <ctype.h>

void readSequence(struct Queue *queue, char *line)
{
    while (*line != '\0')
    {
        while (isspace(*line))
        {
            line++;
        }
        if (*line == '\0')
        {
            return;
        }
        char *end;
        long value = strtol(line, &end, 10);
        if (end == line)
        {
            return;
        }
        line = end;
        push(queue, (int)value);
    }
}