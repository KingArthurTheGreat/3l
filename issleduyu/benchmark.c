#include <stdio.h>
#include <time.h>
#include "deque.h"
#include "sort.h"
#include "write.h"

double timeMs(void)
{
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec * 1000.0 + t.tv_nsec / 1000000.0;
}

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        fprintf(stderr, "Использование: %s <файл>\n", argv[0]);
        return 1;
    }

    FILE *stream = fopen(argv[1], "r");
    if (stream == NULL)
    {
        perror("Ошибка открытия файла");
        return 1;
    }

    deque *input = createDeque();
    if (input == NULL)
    {
        fclose(stream);
        return 1;
    }
    while (writeToDeque(input, stream)==1)
    {
    }

    if(fclose(stream))
    {
        puts("память упала");
    }

    deque *heap = createDeque();
    deque *bubble = createDeque();
    if (heap == NULL || bubble == NULL)
    {
        destroyDeque(input);
        destroyDeque(heap);
        destroyDeque(bubble);
        return 1;
    }
    int a;
    int count = 0;
    while (popForward(input, &a))
    {
        pushBack(heap, a);
        pushBack(bubble, a);
        count++;
    }
    destroyDeque(input);

    printf("Количество элементов: %d\n", count);

    double start = timeMs();
    heapSort(heap);
    printf("heapSort:   %.6f мс\n", timeMs() - start);

    start = timeMs();
    bubbleSort(bubble);
    printf("bubbleSort: %.6f мс\n", timeMs() - start);

    destroyDeque(heap);
    destroyDeque(bubble);
    return 0;
}
