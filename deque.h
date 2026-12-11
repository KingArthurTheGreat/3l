#ifndef DEQUE_H
#define DEQUE_H
#define BLOCK_SIZE 16

typedef struct node
{
    int data;
    struct node *prev;
    struct node *next;
} node;

typedef struct deque
{
    node *first_node;
    node *last_node;
} deque;



char empty(deque *deque);

char pushBack(deque *deque, int a);
char pushForward(deque *deque, int a);

char popBack(deque *deque,int*a);
char popForward(deque *deque,int*a);

char getElement(deque *deque, int number, int *el);

char swapElements(deque *deque, int l, int r);
void clearDeque(deque *deque);
void printDeque(deque *deque);

#endif
