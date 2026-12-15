#ifndef WRITE_H
#define WRITE_H
#include <stdio.h>
#include "deque.h"

void CursorToEndOfLine(FILE *stream);
int writeToDeque(deque *deque, FILE *stream);
char *StringFromDeque(deque *deque);
void writeFromDeque(deque *deque, FILE *stream);

FILE *createFile(void);

#endif
