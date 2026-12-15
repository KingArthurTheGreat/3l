#ifndef DEQUE_H
#define DEQUE_H
#include <stdbool.h>

typedef struct node node;

typedef struct deque deque;

deque *createDeque(void);
void destroyDeque(deque *deque);

bool empty(deque *deque);

bool pushBack(deque *deque, int a);
bool pushForward(deque *deque, int a);

bool popBack(deque *deque, int*a);
bool popForward(deque *deque, int*a);

// bool getElement(deque *deque, int number, int *el);

// bool swapElements(deque *deque, int l, int r);
void clearDeque(deque *deque);

#endif
