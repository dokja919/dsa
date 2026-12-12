#ifndef STACK_H
#define STACK_H

#include <stdbool.h>
#include <stddef.h>

typedef int StackElement;
typedef struct ArrayStack Stack;

Stack *stack_create(void);
void stack_destroy(Stack *stack);
bool stack_push(Stack *stack, StackElement data);
bool stack_pop(Stack *stack, StackElement *data);
bool stack_peek(Stack *stack, StackElement *data);
size_t stack_size(Stack *stack);
bool stak_is_empty(Stack *stack);

#endif