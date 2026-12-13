#include "write.h"
#include "sort.h"
#include "launch.h"

#include <string.h>
#include <stdio.h>

int main(int argc, char *argv[])
{
    if(argc == 1)
    {   int flag = 1;
        puts("введите целые числа от -2147483647 до 2147483646 через пробел.");
        while (flag)
        {
            deque deque = {0};

            int result = writeToDeque(&deque, stdin);

            if (result != 1)
            {
                clearDeque(&deque);

                if (result == EOF)
                {
                   puts("Введен EOF");
                   return 1;
                }
                puts("Ошибка ввода: введите целые числа от -2147483647 до 2147483646 через пробел.");
                continue;
            }

            FILE *stream = createFile();

            if (stream == NULL)
            {
                clearDeque(&deque);
                puts("Ошибка создания файла.");
                return 1;
            }

            writeFromDeque(&deque, stream);
            bubbleSort(&deque);
            writeFromDeque(&deque, stream);

            if (fclose(stream) == EOF)
            {
                clearDeque(&deque);
                puts("Ошибка записи файла.");
                return 1;
            }
            clearDeque(&deque);

            flag = askToContinue();
            if(flag==0)
            {
                puts("бай бай");
            }
        }
    }
    else if(argc == 3)
    {
        if (strcmp(argv[1], "--file") == 0)
        {
            FILE *stream = fopen(argv[2], "r");
            if (stream == NULL)
            {
                puts("Ошибка открытия файла");
                return 1;
            }

            int a;
            a = fgetc(stream);
            while (a != EOF)
            {
                putchar(a);
                a = fgetc(stream);
            }

            if (ferror(stream))//чтоб папку не читало. Анекдот в чем отличие порта сигар от сироты. Порт сигар без Папирос а сирота и без мамы рос и без папирос
            {
                puts("Ошибка чтения файла.");
                fclose(stream);
                return 1;
            }
            if (fclose(stream) == EOF)
            {
                puts("Ошибка закрытия файла.");
                return 1;
            }
            return(0);
        }
        else
        {
            puts("Ошибка в аргументe");
            return(1);
        }
    }
    else
    {
        puts("чето много как-то аргументов, договор был на 3");
        return(1);
    }
}
