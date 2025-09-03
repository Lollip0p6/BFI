#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

struct List {
    uint8_t value;
    struct List *next;
    struct List *prev;
};

struct List *init(){
    struct List *element = malloc(sizeof(*element));
    element->next = NULL;
    element->prev = NULL;
    element->value = 0;
    return element;
}

struct List *getNext(struct List *root){
    if(root->next == NULL){
        struct List *element = malloc(sizeof(*element));
        root->next = element;
        element->prev = root;
        element->next = NULL;
        element->value = 0;
        return element;
    }
    return root->next;
}
struct List *getPrev(struct List *root){
    if(root->prev == NULL){
        struct List *element = malloc(sizeof(*element));
        root->prev = element;
        element->next = root;
        element->prev = NULL;
        element->value = 0;
        return element;
    }
    return root->prev;
}

void freeList(struct List *root){
    while(root->prev != NULL) root = root->prev;
    while(root != NULL){
        struct List *temp = root;
        root = root->next;
        free(temp);
    }
}
