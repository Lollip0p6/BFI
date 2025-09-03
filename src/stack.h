#ifndef STACK_H
#define STACK_H

#include <stdio.h>

struct Stack {
    int value;
    struct Stack *next;
    struct Stack *prev;
};

struct Stack *push(struct Stack *stack, int val);
struct Stack *pop(struct Stack *stack);
void printStack(struct Stack *stack);
void freeStack(struct Stack *stack);

#endif
