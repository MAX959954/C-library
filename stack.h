#ifndef STACK_H
#define STACK_H
#define MAX_SIZE 100

#include <stddef.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C"  {
#endif

typedef struct Stack {
    int* data;
    size_t size;
    size_t capacity;
} Stack;

Stack* initialize (size_t initial_capacity );
void push (Stack* stack , int value);
int pop (Stack* stack);
int peek (Stack* stack);
bool isFull(Stack* stack);
bool isEmpty(Stack* stack);
void stack_grow (Stack* stack);
void stack_print(Stack * stack);
void destroy(Stack* stack);

#ifdef __cplusplus
}
#endif

#endif