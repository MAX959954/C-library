#include "doubleLinkedList.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

DList*  dlist_create(void){
    DList* dlist = (DList*)malloc(sizeof(DList));
    dlist->head = NULL;
    dlist->tail = NULL;
    dlist->size = 0 ;
    return dlist;
};


void dlist_push_back(DList* list, int value){
    DNode* node = (DNode*)malloc(sizeof(DNode));
    node->data = value;
    node->next = NULL;
    node->prev = list->tail;

    if (list->tail) {
        list->tail->next = node;
    }else {
        list->head = node;
    }

    list->tail = node;
    list->size++;
};

void dlist_push_front(DList* list, int value){
    DNode* node = (DNode*)malloc(sizeof(DNode));
    node->data = value;
    node->prev = NULL;
    node->next = list->head;

    if (list->head) {
        list->head->prev = node;
    }else {
        list->tail = node;
    };

    list->head = node;
    list->size++;
};

int dlist_remove(DList* list, int value){
    DNode* cur = list->head;

    while (cur) {
        if (cur->data == value) {
            if (cur->prev) cur->prev->next = cur->next;
            else list->head = cur->next;

            if (cur->next) cur->next->prev = cur->prev;
            else list->tail = cur->prev;

            free(cur);
            list->size--;
            return 1 ;
        }
        cur = cur->next;
    }
    return 0;
};


void dlist_print_forward(const DList* list) {
    DNode* cur = list->head;
    printf("head  -> [");
    while(cur) {
        printf("%d" , cur->data);
        if (cur->next) printf(" -> ");
        cur = cur->next;
    }
    printf("] <- tail\n");
}

void dlist_print_backward(const DList* list) {
    DNode* cur = list->tail;
    printf("tail -> [");
    while (cur) {
        printf("%d" , cur->data);
        if (cur->prev) printf(" <-> ");
        cur = cur->prev;
    };
    printf("] <- head\n");
}

void dlist_destroy(DList* list) {
    DNode* cur = list->head;
    while (cur) {
        DNode* next  = cur->next;
        free(cur);
        cur = next;
    }
    free(list);
}











