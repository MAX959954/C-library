#include <stdio.h>
#include <stdlib.h>
#include "stack.h"

void stack_grow (Stack* stack) {
    stack->capacity *= 2;

    //allocates a brand new block elsewhere, copies all the old 
    // data into it automatically, and frees the old block — 
    // so you don't lose your existing stack elements when growing.
    stack->data = (int*)realloc(stack->data , stack->capacity * sizeof(int));
}

Stack* initialize (size_t initial_capacity  ){
    Stack * stack  = (Stack*) malloc(sizeof(Stack));
    stack->size = 0;
    stack->capacity = initial_capacity > 0 ? initial_capacity : 4;
    stack->data = (int*) malloc(stack->capacity * sizeof(int));
    return stack;
}

void push (Stack* stack , int value){
    if (stack->size == stack->capacity) {
        stack_grow(stack);
    }
    stack->data [stack->size++] = value;
};

int pop (Stack* stack){
    if (stack->size == 0) {
        fprintf(stderr , "stack pop  : stack is empty\n");
        exit(EXIT_FAILURE);
    }
    return stack->data[--stack->size];
};

int peek (Stack* stack){
  if (stack->size == 0) {
    fprintf(stderr , "stack is empty\n");
    exit(EXIT_FAILURE);
  }
  return stack->data[stack->size - 1];
};

bool isFull(Stack* stack){
    if  (stack->size == stack->capacity) {
        return true;
    }
    return false;
};

bool isEmpty(Stack* stack){
    if (stack->size == 0 ) {
        return true;
    }else {
        return false;
    }
};

void stack_print(Stack * stack) {
    printf("[");
    for(size_t  i = 0 ; i < stack->size; i++ ) {
        printf("%d" , stack->data[i]);
        if (i + 1 < stack->size) printf(", ");
    }
    printf("]\n");

};

void destroy(Stack* stack) {
    free(stack->data);
    free(stack);
}