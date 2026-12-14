#include <stdio.h>
#include "launch.h"
#include "write.h"
bool askToContinue(void)
{
    while (1)
    {
        puts("Вы хотите повторить выполнение программы? (y/n)");

        int fs = getchar();

        if (fs == EOF)
            return false;

        if (fs == '\n')
        {
            puts("Ошибка ввода. Введите y или n.");
            continue;
        }

        int ss = getchar();

        if (ss == '\n' || ss == EOF)
        {
            if (fs == 'y' || fs == 'Y')
                return true;

            if (fs == 'n' || fs == 'N')
                return false;
        }
        else
            CursorToEndOfLine(stdin);

        puts("Ошибка ввода. Введите y или n.");
    }
}