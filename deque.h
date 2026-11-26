#ifndef DEQUE_H
#define DEQUE_H
#define BLOCK_SIZE 16


typedef struct node
{

    int data;
    node *prev;
    node *next;
    
}node;

typedef struct deque
{

    node* first_node;
    node* last_node;

}deque;

char empty(deque* deque);
char pushBack(deque *deque, int a );
char popBack(deque *deque);
char pushForward(deque *deque, int a);
char popForward(deque *deque);
static char createNode(deque *deque, char side);
static char deleteNode(deque *deque,char side);
#endif