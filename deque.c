#include "deque.h"
#include <stdio.h>
#include <stdlib.h>

char empty(deque *deque)
{
    return deque == NULL || deque->first_node == NULL;//если не иниициализировал дэк или он реально пустой
}

//чувак которому свят рассказывал говорил, что начинка дэка должна быть спрятана от конечного юзера, и он не должен ей пользоваться, поэтому статик
//создать узел, 0 ошибка, 1 - все норм
static char createNode(deque *deque, char side)
{
    if (deque == NULL || (side != 'b' && side != 'f'))
    {
        return 0;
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
    return 1;
}

static char deleteNode(deque *deque, char side)//0 ошибка с аргументами, 1 - все норм
{
    if (empty(deque) || (side != 'b' && side != 'f'))
    {
        return 0;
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
    return 1;
}

char pushBack(deque *deque, int a)//элемент вперед помещаем
{
    if (!createNode(deque, 'b'))
        return 0;
    deque->last_node->data = a;
    return 1;
}

char pushForward(deque *deque, int a)//элемент назад помещаем
{
    if (!createNode(deque, 'f'))
        return 0;
    deque->first_node->data = a;
    return 1;
}

char popForward(deque *deque, int*a)//0 если пустой, 1 если вернул элемент по указателю
{
    if (empty(deque))
    {
        return 0;
    }
    *a = deque->first_node->data;
    deleteNode(deque, 'f');
    return 1;
}

char popBack(deque *deque,int* a)//0 если пустой, 1 если вернул элемент по указателю
{
    if (empty(deque))
    {
        return 0;
    }
    *a = deque->last_node->data;
    deleteNode(deque, 'b');
    return 1;
}

char getElement(deque*deque, int number, int* el)//получаем значение элемента по номеру. если номер от 0 до размера дэка то 1, иначе 0(отриц номер и т.п)
{
    char flag = 1;
    struct deque temp = {0};
    int element;
    while(number > 0 && popForward(deque,&element))
    {
        pushBack(&temp,element);
        number--;
    }

    if(number == 0 && !empty(deque))
        *el = deque->first_node->data;
    else
        flag = 0;

    while(popBack(&temp,&element))
        pushForward(deque,element);

    return(flag);
}

char swapElements(deque *deque, int l, int r)//меняю 2 элемента местами
{
    if (empty(deque) || l > r || l < 0)
        return(0);

    struct deque temp = {0};
    int element, left = 0, right = 0;
    int number = 0;
    char flag = 0;
    while(popForward(deque,&element))
    {
        if (!pushForward(&temp,element))
        {
            pushForward(deque,element);
            break;
        }
        if (number == l)
            left = element;
        if (number == r)
        {
            right = element;
            flag = 1;
            break;
        }
        number++;
    }

    while(popForward(&temp,&element))
    {
        if (flag == 1 && number == l)
            element = right;
        else if (flag == 1 && number == r)
            element = left;
        if (!pushForward(deque,element))
        {
            clearDeque(&temp);
            return(0);
        }
        number--;
    }
    return(flag);
}

void clearDeque(deque *deque)
{
    while (!empty(deque))
        deleteNode(deque, 'f');
}

void printDeque(deque *deque)
{
    if (deque != NULL)
    {
        for (node *a = deque->first_node; a != NULL; a = a->next)
            printf("%d%s", a->data, a->next == NULL ? "" : " ");
    }
    putchar('\n');
}
