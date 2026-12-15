#include <stddef.h>
#include "sort.h"

static bool bubbleIter(deque *from, deque *to)
{
    int first, second;
    if (!popForward(from, &first))
        return false;

    bool swapped = false;
    while (popForward(from, &second))
    {
        if (first > second)
        {
            pushBack(to, second);
            swapped = true;
        }
        else
        {
            pushBack(to, first);
            first = second;
        }
    }
    pushBack(to, first);
    return swapped;
}

void bubbleSort(deque *d)
{
    if (empty(d))
        return;

    deque *temp = createDeque();
    deque *sorted = createDeque();
    int value;
    while (bubbleIter(d, temp))
    {
        if (!bubbleIter(temp, d))
            break;

        popBack(d, &value);
        pushForward(sorted, value);
    }

    while (popForward(temp, &value))
        pushBack(d, value);
    while (popForward(sorted, &value))
        pushBack(d, value);

    destroyDeque(temp);
    destroyDeque(sorted);
}

typedef struct
{
    int root;
    deque *left;
    deque *right;
} branch;

static void compareRoot(deque *branch, int *root, deque **larger)//сравниваем корень со его след вершиной из данной его ветки; 
{
    int child;
    if (!popForward(branch, &child))
        return;

    if (child > *root)
    {
        if (*larger)
            pushForward(*larger, *root);
        *larger = branch;
        *root = child;
    }
    else
        pushForward(branch, child);
}

static void heapify(deque *deque, bool build);

static void siftDown(int *root, deque *left, deque *right)//функция просеивания корня берем корень и указатели на левую ветвь дерева и правую
{
    int previous = *root;
    struct deque *larger = NULL;
    compareRoot(left, root, &larger);
    compareRoot(right, root, &larger);
    if (larger)
    {
        pushForward(larger, previous);
        heapify(larger, false);//без тру, т.к все под ним уже куча
    }
}

static void heapify(deque *deque, bool build)//строим одинарное дерево, если build = true, то мы перестраиваем наше дерево в бинарное рекурсивно; в конце вызываем функцию просеивания корня;
{
    int root, value;
    if (!popForward(deque, &root))
        return;
    if (empty(deque))
    {
        pushForward(deque, root);
        return;
    }

    struct deque *left = createDeque();
    struct deque *right = createDeque();
    while (popForward(deque, &value))
    {
        pushBack(left, value);
        if (popForward(deque, &value))
            pushBack(right, value);
    }

    if (build)
    {
        heapify(left, true);
        heapify(right, true);
    }

    siftDown(&root, left, right);
    pushBack(deque, root);
    while (popForward(left, &value))
    {
        pushBack(deque, value);
        if (popForward(right, &value))
            pushBack(deque, value);
    }
    destroyDeque(left);
    destroyDeque(right);
}



static void buildBranch(branch *branch)//строю ветки одинарного дерева, но как бы бинарного чтобы удовлетворяло условию кучи
{
    heapify(branch->left, true);
    heapify(branch->right, true);
    siftDown(&branch->root, branch->left, branch->right);
}

static void pushPair(deque *deque, int first, int second)
{
    if (first > second)
    {
        pushForward(deque, first);
        pushForward(deque, second);
    }
    else
    {
        pushForward(deque, second);
        pushForward(deque, first);
    }
}

void heapSort(deque *deque)
{
    int root, value;
    branch left, right;
    if (!popForward(deque, &root))
        return;
    if (!popForward(deque, &left.root))
    {
        pushForward(deque, root);
        return;
    }
    if (!popForward(deque, &right.root))
    {
        pushPair(deque, root, left.root);
        return;
    }

    left.left = createDeque();
    left.right = createDeque();
    right.left = createDeque();
    right.right = createDeque();

    while (popForward(deque, &value))
    {
        pushBack(left.left, value);
        if (popForward(deque, &value))
            pushBack(right.left, value);
        if (popForward(deque, &value))
            pushBack(left.right, value);
        if (popForward(deque, &value))
            pushBack(right.right, value);
    }

    buildBranch(&left);
    buildBranch(&right);

    while (true)
    {
        branch *larger = left.root > right.root ? &left : &right;
        if (larger->root > root)
        {
            value = root;//используем как вспомогательную, а че ей простаивать за зря
            root = larger->root;
            larger->root = value;
            siftDown(&larger->root, larger->left, larger->right);
        }

        pushForward(deque, root);
        if (!popBack(left.left, &root))
            break;

        struct deque *temp = left.left;//тут мы перекручиваем дерево, чтобы элементы убирались не с одной части лево лево, а циклично
        left.left = left.right;
        left.right = temp;

        branch next = left;
        left = right;
        right = next;
    }

    pushPair(deque, left.root, right.root);//помещаем последние 2 корня

    destroyDeque(left.left);
    destroyDeque(left.right);
    destroyDeque(right.left);
    destroyDeque(right.right);
}
