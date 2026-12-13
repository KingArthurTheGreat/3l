#include "sort.h"
#include <limits.h>

void bubbleSort(deque *deque)
{
    int i = 0;
    int len = 0;
    int first,second;
    char flag = 1;
    while(getElement(deque, i+1 ,&second))
    {
        len++;
        i++;
    }
    while(flag)
    {
        flag = 0;
        i=0;
        getElement(deque,i,&first);
        while(i < len && getElement(deque, i+1 ,&second))
        {
            if(first>second)
            {
                swapElements(deque,i,i+1);
                flag = 1;
            }
            else
                first=second;
            i++;
        }
        len--;
    }
}

static char heapify(deque *deque, int root, int count)
{
    while (root < count / 2)
    {
        int child = 2 * root + 1;
        int rootValue, childValue;
        if (!getElement(deque, root, &rootValue) || !getElement(deque, child, &childValue))
            return 0;

        if (child + 1 < count)
        {
            int rightValue;
            if (!getElement(deque, child + 1, &rightValue))
                return 0;
            if (rightValue > childValue)
            {
                child++;
                childValue = rightValue;
            }
        }

        if (rootValue >= childValue)
            break;
        if (!swapElements(deque, root, child))
            return 0;
        root = child;
    }

    return 1;
}

char heapSort(deque *deque)
{
    if (!deque)
        return 0;

    int count = 0;
    int value;
    while (getElement(deque, count, &value))
    {
        if (count == INT_MAX)
            return 0;
        count++;
    }

    for (int parent = count / 2; parent > 0; parent--)
        if (!heapify(deque, parent - 1, count))
            return 0;

    for (int end = count - 1; end > 0; end--)
        if (!swapElements(deque, 0, end) || !heapify(deque, 0, end))
            return 0;

    return 1;
}
