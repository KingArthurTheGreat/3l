#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <limits.h>
#include <ctype.h>
#include <time.h>
#include "deque.h"
#include "write.h"
#define FILE_NAME_SIZE 64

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

char *StringIzDeque(deque *deque)
{
    if (deque == NULL)
        return NULL;

    int len = 0;
    char *str =(char*)malloc(2);
    if (str == NULL)
        return NULL;

    int el;
    for (int i = 0; getElement(deque, i, &el); i++)
    {
        char *format = i ? " %d" : "%d";//чтоб первое число без пробела было
        int n = snprintf(NULL, 0, format, el);
        char *temp = (char*)realloc(str, len + n + 2);
        if (temp == NULL)
        {
            free(str);
            return NULL;
        }
        str = temp;
        snprintf(str + len, n + 1, format, el);
        len += n;
    }
    str[len] = '\n';
    str[len + 1] = '\0';
    return str;
}

void writeFromDeque(deque *deque, FILE *stream)
{
    int i = 0;
    int el;
    while (getElement(deque, i, &el))
    {
        fprintf(stream,"%d ",el);
        i++;
    }
    fputc('\n',stream);
}
