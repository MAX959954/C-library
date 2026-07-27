#include "linkedList.h"
#include <stdio.h>
#include <stdlib.h>

LinkedList* listCreate (void) {
    LinkedList* list = (LinkedList*) malloc(sizeof(LinkedList));
    list->head = NULL;
    list->size = 0 ;
    return list;
};

void listPushBack(LinkedList* list , int value) {
    Node* node = (Node*) malloc(sizeof(Node));
    node->data = value;
    node->next = NULL;

    if (!list->head) {
        list->head = node;
    }else {
        Node* cur = list->head;
        while (cur->next) cur = cur->next;
        cur->next = node;
    }
    list->size++;
};

void listPushFront (LinkedList * list , int value){
    Node* node = (Node*) malloc(sizeof(Node));
    node->data = value;
    node->next = list->head;
    list->head = node;
    list->size++;
};

int listRemove (LinkedList * list , int value){
    Node* cur = list->head;
    Node* prev = NULL;

    while (cur) {
        if  (cur->data == value) {
            if (prev) {
                prev->next = cur->next;
            }else {
                list->head = cur->next;
            }
            free(cur);
            list->size--;
            return 1;
        }
        prev = cur;
        cur = cur->next;
    }
    return 0;
};

int listContains(const LinkedList * list , int value){
    Node* cur = list->head;
    
    while(cur) {
        if (cur->data == value) {
            return 1;
        }else {
            cur = cur->next;
        }
    }
    return 0;
};

void listDestroy (LinkedList * list){
    Node* cur = list->head;
    while (cur) {
        Node* next = cur->next;
        free(cur);
        cur = next;
    }
    free(list);
}

void listPrint(LinkedList * list){
    Node* cur = list->head;
    printf("[");
    while (cur) {
        printf("%d" , cur->data);
        if (cur->next) {
            printf(" -> ");
        }
        cur = cur->next;
    }
    printf("]\n");
}
