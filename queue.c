#include "queue.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h> 

static void queue_grow(Queue* q) {
    size_t new_capacity = q->capacity * 2;
    int* new_data = (int*)malloc(new_capacity * sizeof(int));

    for(size_t i = 0 ; i < q->size; i++) {
        new_data[i] = q->data[(q->head + i) % q->capacity];
    }

    free(q->data);
    q->data = new_data;
    q->capacity = new_capacity;
    q->head = 0;
    q->tail = q->size;
}

Queue* queue_create(size_t initial_capacity) {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->capacity =  initial_capacity > 0 ? initial_capacity : 4;
    q->tail = 0;
    q->head = 0;
    q->size = 0;
    q->data = (int*)malloc(q->capacity * sizeof(int));
    return q;
}

void queue_enqueue(Queue* q , int value){
    if (q->size == q->capacity) {
        queue_grow(q);
    }
    q->data[q->tail] = value;
    q->tail = (q->tail + 1) % q->capacity;
    q->size++;
}

int queue_dequeue(Queue* q) {
    if (q->size == 0) {
        fprintf(stderr , "queue is empty \n");
        exit(EXIT_FAILURE);
    }
    int value = q->data[q->head];
    q->head = (q->head + 1) % q->capacity;
    q->size--;
    return  value;
}

int queue_peek(const Queue* q){
    if (q->size == 0) {
        fprintf(stderr , "queue is empty\n");
        exit(EXIT_FAILURE);
    }   
    return q->data[q->head];
}

int is_empty_queue(const Queue* q){
    return q->size == 0;
}

void queue_print(const Queue* q){
    printf("front -> [");
    for (size_t i = 0 ; i < q->size; i++) {
        printf("%d" , q->data[(q->head + i) % q->capacity]);
        if (i + 1 < q->size) printf(", ");
    }
    printf("] <- back\n");
}

void queue_destroy(Queue* q){
    free(q->data);
    free(q);
}