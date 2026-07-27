#ifndef QUEUE_H
#define QUEUE_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Queue {
    int* data;
    size_t capacity;
    size_t size;
    size_t head; //index for dequeue
    size_t tail; //index for enqueue
} Queue;

Queue* queue_create(size_t initial_capacity); 
void queue_enqueue(Queue* q , int value);
int queue_dequeue(Queue* q);
int queue_peek(const Queue* q);
int is_empty_queue(const Queue* q);

void queue_print(const Queue* q);
void queue_destroy(Queue* q);

#ifdef __cplusplus
}
#endif

#endif 