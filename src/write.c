#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <ctype.h>
#include <time.h>

#include "deque.h"
#include "write.h"

#define FILE_NAME_SIZE 64
#define STRING_SIZE 120002//край 10000 символов, типа инт, максимум инт содержит 12 символов с -,+ пробелы между ними; +\n + \0

void CursorToEndOfLine(FILE *stream)
{
    fscanf(stream, "%*[^\n]");
    fgetc(stream);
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

int writeToDeque(deque *deque, FILE *stream)
{
    int a = fgetc(stream);

    if (a == EOF)
        return EOF;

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
            if (a != EOF && a != '\n')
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
            if (a != EOF && a != '\n')
                CursorToEndOfLine(stream);
            return 0;
        }
        pushBack(deque, number * sign);
        hasNumber = 1;
    }

    return hasNumber;
}

char *StringFromDeque(deque *deque)
{
    if (deque == NULL)
        return NULL;

    char *str = (char*)malloc(STRING_SIZE);
    if (str == NULL)
        return NULL;

    struct deque *temp = createDeque();
    if (temp == NULL)
    {
        free(str);
        return NULL;
    }

    int el;
    int len = 0;
    while (popForward(deque, &el))
    {
        pushBack(temp, el);
        int available = STRING_SIZE - len - 1;
        int n = snprintf(str + len, available, "%d ", el);
        if (n >= available)
        {
            free(str);
            str = NULL;
            break;
        }
        len += n;
    }

    while (popBack(temp, &el))
        pushForward(deque, el);
    destroyDeque(temp);

    if (str != NULL)
    {
        str[len] = '\n';
        str[len + 1] = '\0';
    }
    return str;
}

void writeFromDeque(deque *deque, FILE *stream)
{
    struct deque *temp = createDeque();
    if (temp == NULL)
        return;

    int el;
    while (popForward(deque, &el))
    {
        fprintf(stream,"%d ",el);
        pushBack(temp, el);
    }
    while (popBack(temp, &el))
        pushForward(deque, el);
    destroyDeque(temp);
}
