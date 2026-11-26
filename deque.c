#include "deque.h"
#include <stddef.h>
#include <stdlib.h>

char empty(deque *deque)//проверка на пустоту дэка
{
    if (deque->first_node=NULL)
    {
        return(1);
    }
    return(0);
}

static char createNode(deque *deque,char side)//создаем узел 
{
    node* a = (node*)malloc(sizeof(node));
    if (a==NULL)
    {
        return(-1);
    }

    if (side == 'b')
    {
        a->prev = deque->last_node;
        a->next = NULL;
        deque->last_node = a;
        if(deque->first_node==NULL)
        {
            deque->first_node = deque->last_node;
        }
    }
    if (side == 'f')
    {
        a->next = deque->first_node;
        a->prev = NULL;
        deque->first_node = a;
        if(deque->last_node==NULL)
        {
            deque->last_node = deque->first_node;
        }
    }
}

static char deleteNode(deque *deque,char side)//удаляем узел
{
    if(side == 'b')
    {
        node *suply=deque->last_node;
        deque->last_node = deque->last_node->prev;
        if(deque->first_node==suply)
        {
            deque->first_node = NULL;
        }
        free(suply);
    }
    if(side == 'f')
    {
        node *suply=deque->first_node;
        deque->first_node = deque->first_node->next;
        if(deque->last_node==suply)
        {
            deque->last_node = NULL;
        }
        free(suply);
    }
}

char pushBack(deque *deque,int a)//добавление элемента вперед
{
    if(empty == 1)
    {
        createNode(deque,'f');
        deque->front_index = -1;
        deque->back_index = 0;
    }
    if (deque->back_index == 16)
    {
        createNode(deque,'b');
        deque->back_index=0;
    }
    deque->last_node->data[deque->back_index]=a;
    deque->back_index++;
}

char pushForward(deque *deque,int a)//добавление элемента вперед
{
    if(empty == 1)
    {
        createNode(deque,'f');
        deque->front_index = 15;
        deque->back_index = 16;
    }
    if (deque->front_index == -1)
    {
        createNode(deque,'f');
        deque->back_index=0;
    }
    deque->first_node->data[deque->front_index]=a;
    deque->front_index--;
}