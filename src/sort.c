#include "sort.h"
#include <limits.h>

void bubbleSort(deque *deque)
{
    int i = 0;
    int count = 0;
    int first,second;
    while(getElement(deque, i+1 ,&second))
    {
        count++;
        i++;
    }
    while(count!=0)
    {
        i=0;
        getElement(deque,i,&first);
        while(i < count && getElement(deque, i+1 ,&second))
        {
            if(first>second)
            {
                swapElements(deque,i,i+1);
            }
            else
                first=second;
            i++;
        }
        count--;
    }
}

static void heapify(deque *deque, int root, int count)
{
    while (root < count / 2)
    {
        int child = 2 * root + 1;
        int rootValue, childValue;
        getElement(deque, root, &rootValue);
        getElement(deque, child, &childValue);

        if (child + 1 < count)
        {
            int rightValue;
            getElement(deque, child + 1, &rightValue);

            if (rightValue > childValue)
            {
                child++;
                childValue = rightValue;
            }
        }

        if (rootValue >= childValue)
            break;
        swapElements(deque, root, child);
        root = child;
    }
}

void heapSort(deque *deque)
{
    int count = 0;
    int value;

    while (getElement(deque, count, &value))
    {
        count++;
    }

    for (int parent = count / 2; parent > 0; parent--)
        heapify(deque, parent - 1, count);

    for (int end = count - 1; end > 0; end--)
    {
        swapElements(deque, 0, end);
        heapify(deque, 0, end);
    }
}
