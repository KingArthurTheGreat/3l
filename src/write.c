#include <stdio.h>
#include <limits.h>
#include <ctype.h>
#include <time.h>
#include "deque.h"

#define FILE_NAME_SIZE 64

static void CursorToEndOfLine(FILE *stream)
{
    fscanf(stream, "%*[^\n]");
    fgetc(stream);
}

int writeToDeque(deque *deque, FILE *stream)
{
    int a = fgetc(stream);
    int hasNumber = 0;

    while (a != EOF && a != '\n')
    {
        int sign = 1;
        int number = 0;

        while (a != EOF && a != '\n' && isspace(a))
            a = fgetc(stream);

        if (a == EOF || a == '\n')
            break;

        while (a == '-' || a == '+')
        {
            if (a == '-')
                sign *= -1;

            a = fgetc(stream);
        }

        if (!isdigit(a))
        {
            CursorToEndOfLine(stream);
            return 0;
        }

        while (isdigit(a))
        {
            int digit = a - '0';

            if (number > (INT_MAX - digit) / 10)
            {
                CursorToEndOfLine(stream);
                return 0;
            }
            number = number * 10 + digit;
            a = fgetc(stream);
        }

        if (a != EOF && !isspace(a))
        {
            CursorToEndOfLine(stream);
            return 0;
        }
        if (sign == 1 && number == INT_MAX)
        {
            CursorToEndOfLine(stream);
            return 0;
        }
        pushBack(deque, number * sign);
        hasNumber = 1;
    }

    return hasNumber && !ferror(stream);
}

FILE *createFile(void)
{
    time_t now = time(NULL);

    if (now == (time_t)-1)
        return NULL;

    struct tm *t = localtime(&now);

    if (t == NULL)
        return NULL;

    char filename[FILE_NAME_SIZE];

    if (strftime(filename, sizeof(filename), "logs/%Y-%m-%d_%H-%M-%S.txt", t) == 0)
        return NULL;

    return fopen(filename, "w");
}
