#include <stdio.h>
#include "launch.h"
#include "write.h"
int askToContinue(void)
{
    while (1)
    {
        puts("Вы хотите повторить выполнение программы? (y/n)");

        int fs = getchar();

        if (fs == EOF)
            return 0;

        if (fs == '\n')
        {
            puts("Ошибка ввода. Введите y или n.");
            continue;
        }

        int ss = getchar();

        if (ss == '\n' || ss == EOF)
        {
            if (fs == 'y' || fs == 'Y')
                return 1;

            if (fs == 'n' || fs == 'N')
                return 0;
        }
        else
            CursorToEndOfLine(stdin);

        puts("Ошибка ввода. Введите y или n.");
    }
}