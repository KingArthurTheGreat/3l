#include "write.h"
#include "sort.h"

#include <stdio.h>
int main(int argc, char *argv[])
{
    if(argc == 1)
    {
        createFile();
        deque deque = {0};
        while (1)
        {
            if (!writeToDeque(&deque, stdin))
            {
                clearDeque(&deque);
                fputs("Ошибка ввода: введите целые числа от -2147483648 до 2147483647 через пробел.\n",stdout);

            }
            heapSort(&deque);
            printDeque(&deque);
        }
    }
}
