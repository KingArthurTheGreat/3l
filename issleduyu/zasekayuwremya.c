#include <stdio.h>
#include <time.h>
#include "deque.h"
#include "sort.h"
#include "write.h"

double timeMs(void)
{
    return clock() * 1000.0 / CLOCKS_PER_SEC;
}

bool benchmark(char *filename, FILE *output)
{
    FILE *stream = fopen(filename, "r");
    if (stream == NULL)
        return false;

    deque *heap = createDeque();
    while (writeToDeque(heap, stream) == 1)
    {
    }

    double start = timeMs();
    heapSort(heap);
    double heapTime = timeMs() - start;
    destroyDeque(heap);

    rewind(stream);
    deque *bubble = createDeque();
    while (writeToDeque(bubble, stream) == 1)
    {
    }
    fclose(stream);

    start = timeMs();
    bubbleSort(bubble);
    double bubbleTime = timeMs() - start;

    int a;
    int count = 0;
    while (popForward(bubble, &a))
        count++;
    destroyDeque(bubble);
    return fprintf(output, "%d\t%.6f\t%.6f\n", count, heapTime, bubbleTime) >= 0;
}

int main(void)
{
    int sizes[] = {5, 10, 15, 20, 25, 50, 75, 100, 200, 300, 400, 500, 1000, 1500, 2000, 2500, 3000, 3500, 4000, 4500, 5000, 5500, 6000, 6500, 7000, 7500, 8000, 8500, 9000, 9500, 10000, 10500, 11000, 11500, 12000, 12500, 13000, 13500, 14000, 14500, 15000};
    char filename[64];
    char *folder = "issleduyu/random";
    FILE *output = fopen("issleduyu/results.txt", "w");
    if (output == NULL)
    {
        folder = "random";
        output = fopen("results.txt", "w");
        if (output == NULL)
            return 1;
    }

    for (int i = 0; i < (int)(sizeof(sizes) / sizeof(sizes[0])); i++)
    {
        snprintf(filename, sizeof(filename), "%s/%d.txt", folder, sizes[i]);
        if (!benchmark(filename, output))
        {
            puts(filename);
            fclose(output);
            return 1;
        }
    }

    return fclose(output) != 0;
}
