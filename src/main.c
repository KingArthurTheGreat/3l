#include "write.h"
#include "sort.h"
#include "launch.h"

#include <string.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    if(argc == 1 || (argc != 1 && strcmp(argv[1], "--file")))
    {   int flag = 1;
        puts("введите целые числа от -2147483647 до 2147483646 через пробел.");
        while (flag)
        {
            deque *d = createDeque();
            if (d == NULL)
                return 1;

            int result = writeToDeque(d, stdin);

            if (result != 1)
            {
                destroyDeque(d);
                puts("Ошибка ввода: введите целые числа от -2147483647 до 2147483646 через пробел.");
                continue;
            }

            FILE *stream = createFile();

            if (stream == NULL)
            {
                destroyDeque(d);
                puts("Ошибка создания файла.");
                return 1;
            }

            char *line = StringIzDeque(d);
            if (line == NULL || fputs(line, stream) == EOF)
            {
                free(line);
                fclose(stream);
                destroyDeque(d);
                return 1;
            }
            free(line);

            bubbleSort(d);

            line = StringIzDeque(d);
            if (line == NULL || fputs(line, stream) == EOF)
            {
                free(line);
                fclose(stream);
                destroyDeque(d);
                return 1;
            }
            free(line);

            if (fclose(stream) == EOF)
            {
                destroyDeque(d);
                puts("Ошибка записи файла.");
                return 1;
            }
            destroyDeque(d);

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

            char *line = NULL;
            size_t len = 0;

            while (getline(&line, &len, stream) != -1)
            {
                fputs(line, stdout);
            }
            free(line);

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
            puts("Недопустимый аргумент");
            return(1);
        }
    }
    else
    {
        puts("чето много как-то аргументов, договор был на 3");
        return(1);
    }
}
