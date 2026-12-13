#ifndef WRITE_H
#define WRITE_H
#include <stdio.h>
#include "deque.h"

int writeToDeque( deque *deque, FILE *stream);

FILE *createFile(void);

#endif
