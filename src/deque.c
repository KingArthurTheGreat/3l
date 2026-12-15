#include "deque.h"
#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *prev;
    struct node *next;
};
struct deque
{
    node *first_node;
    node *last_node;
};

deque *createDeque(void)
{
    deque *d =(deque *)malloc(sizeof(*d));
    if (d == NULL)
    {
        puts("АЛАРМ, ПАМЯТЬ КАПУТ");
        exit(1);
    }

    d->first_node = NULL;
    d->last_node = NULL;
    return d;
}

bool empty(deque *deque)
{
    return deque == NULL || deque->first_node == NULL;//если не иниициализировал дэк или он реально пустой
}

static bool deleteNode(deque *deque, char side);

void clearDeque(deque *deque)
{
    while (!empty(deque))
        deleteNode(deque, 'f');
}

void destroyDeque(deque *d)
{
    clearDeque(d);
    free(d);
}

//чувак которому свят рассказывал говорил, что начинка дэка должна быть спрятана от конечного юзера, и он не должен ей пользоваться, поэтому статик
//создать узел, 0 ошибка, 1 - все норм
static bool createNode(deque *deque, char side)
{
    if (deque == NULL || (side != 'b' && side != 'f'))
    {
        return false;
    }
    node *a = (node *)malloc(sizeof(*a));
    if (a == NULL)
    {
        puts("АЛАРМ, ПАМЯТЬ КАПУТ");
        exit(0);
    }
    if (side == 'b')
    {
        a->prev = deque->last_node;
        a->next = NULL;
        if (deque->last_node != NULL)
            deque->last_node->next = a;
        deque->last_node = a;
        if (deque->first_node == NULL)
            deque->first_node = deque->last_node;
    }
    if (side == 'f')
    {
        a->next = deque->first_node;
        a->prev = NULL;
        if (deque->first_node != NULL)
            deque->first_node->prev = a;
        deque->first_node = a;
        if (deque->last_node == NULL)
            deque->last_node = deque->first_node;
    }
    return true;
}

static bool deleteNode(deque *deque, char side)//0 ошибка с аргументами, 1 - все норм
{
    if (empty(deque) || (side != 'b' && side != 'f'))
    {
        return false;
    }
    if (side == 'b')
    {
        node *suply = deque->last_node;
        deque->last_node = deque->last_node->prev;
        if (deque->last_node != NULL)
            deque->last_node->next = NULL;
        if (deque->first_node == suply)
            deque->first_node = NULL;
        free(suply);
    }
    if (side == 'f')
    {
        node *suply = deque->first_node;
        deque->first_node = deque->first_node->next;
        if (deque->first_node != NULL)
            deque->first_node->prev = NULL;
        if (deque->last_node == suply)
            deque->last_node = NULL;
        free(suply);
    }
    return true;
}

bool pushBack(deque *deque, int a)//элемент назад помещаем
{
    if (!createNode(deque, 'b'))
        return false;
    deque->last_node->data = a;
    return true;
}

bool pushForward(deque *deque, int a)//элемент вперед помещаем
{
    if (!createNode(deque, 'f'))
        return false;
    deque->first_node->data = a;
    return true;
}

bool popForward(deque *deque, int*a)//0 если пустой, 1 если вернул элемент по указателю
{
    if (empty(deque))
    {
        return false;
    }
    *a = deque->first_node->data;
    deleteNode(deque, 'f');
    return true;
}

bool popBack(deque *deque,int* a)//0 если пустой, 1 если вернул элемент по указателю
{
    if (empty(deque))
    {
        return false;
    }
    *a = deque->last_node->data;
    deleteNode(deque, 'b');
    return true;
}

// bool getElement(deque*deque, int number, int* el)//получаем значение элемента по номеру. если номер от 0 до размера дэка то 1, иначе 0(отриц номер и т.п)
// {
//     char flag = true;
//     struct deque temp = {0};
//     int element;
//     while(number > 0 && popForward(deque,&element))
//     {
//         pushBack(&temp,element);
//         number--;
//     }

//     if(number == 0 && !empty(deque))
//         *el = deque->first_node->data;
//     else
//         flag = false;

//     while(popBack(&temp,&element))
//         pushForward(deque,element);

//     return(flag);
// }

// bool swapElements(deque *deque, int l, int r)//меняю 2 элемента местами
// {
//     if (empty(deque) || l > r || l < 0)
//         return(false);

//     struct deque temp = {0};
//     int element, left = 0, right = 0;
//     int number = 0;
//     char flag = false;
//     while(popForward(deque,&element))
//     {
//         if (!pushForward(&temp,element))
//         {
//             pushForward(deque,element);
//             break;
//         }
//         if (number == l)
//             left = element;
//         if (number == r)
//         {
//             right = element;
//             flag = true;
//             break;
//         }
//         number++;
//     }

//     while(popForward(&temp,&element))
//     {
//         if (flag == true && number == l)
//             element = right;
//         else if (flag == true && number == r)
//             element = left;
//         if (!pushForward(deque,element))
//         {
//             clearDeque(&temp);
//             return(false);
//         }
//         number--;
//     }
//     return(flag);
// }


