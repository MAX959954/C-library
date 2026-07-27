#ifndef DOUBLELINKEDLIST_H
#define DOUBLELINKEDLIST_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct DNode {
    int data;
    struct DNode* prev;
    struct DNode* next;
} DNode;

typedef struct {
    DNode* head;
    DNode* tail;
    size_t size;
} DList;

DList* dlist_create(void);
void dlist_push_back(DList* list, int value);
void dlist_push_front(DList* list, int value);

int dlist_remove(DList* list, int value);
void dlist_print_forward(const DList* list);
void dlist_print_backward(const DList* list);
void dlist_destroy(DList* list);

#ifdef __cplusplus
}
#endif

#endif 

