#include <stdio.h>
#include <stdlib.h>

struct Stack {
    int value;
    struct Stack *next;
    struct Stack *prev;
};

struct Stack *push(struct Stack *stack, int val){
    struct Stack *element = malloc(sizeof(*element));
    element->value = val;
    element->next  = NULL;
    element->prev  = NULL;

    if(stack != NULL){
        stack->next = element;
        element->prev = stack;
    }

    return element;
}

struct Stack *pop(struct Stack *stack){
    if(stack == NULL) return NULL;

    struct Stack *prev = stack->prev;
    free(stack);
    if(prev != NULL){
        prev->next = NULL;
    }
    return prev;
}

void printStack(struct Stack *stack){
    printf("stack: ");
    while(stack != NULL){
        printf("%d ", stack->value);
        stack = stack->prev;
    }
    printf("\n");
}

void freeStack(struct Stack *stack){
    while(stack != NULL){
        stack = pop(stack);
    }
}
