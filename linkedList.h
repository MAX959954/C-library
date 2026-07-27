#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
    size_t size;
}LinkedList;

LinkedList* listCreate (void);
void listPushBack(LinkedList* list , int value);
void listPushFront (LinkedList * list , int value);
int listRemove (LinkedList * list , int value);

int listContains(const LinkedList * list , int value);
void listDestroy (LinkedList * list);
void listPrint(LinkedList * list);

#ifdef __cplusplus
}
#endif

#endif 


