#ifndef LIST_H
#define LIST_H

#include <stdio.h>
#include <stdint.h>

struct List {
    uint8_t value;
    struct List *next;
    struct List *prev;
};

struct List *getNext(struct List *root);
struct List *getPrev(struct List *root);
struct List *init(void);
void freeList(struct List *root);

#endif
