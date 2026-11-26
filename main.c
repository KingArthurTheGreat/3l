#include "deque.h"

int main(void)
{
    deque a = {0};
    if (pushBack(&a,5) != 0 || pushForward(&a,6) != 0)
    {
        clearDeque(&a);
        return 1;
    }
    printDeque(&a);
    clearDeque(&a);
    printDeque(&a);
    return(0);
}
