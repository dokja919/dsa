#include "stack.h"
#include <stdbool.h>
#include <stdlib.h>

enum {
    STACK_INITIAL_CAPACITY = 8 // 16
};

struct ArrayStack {
    StackElement *elements;
    size_t capacity;
    size_t size;
};

Stack *stack_create(void)
{
    Stack *stack = malloc(sizeof(*stack));
    if (stack == NULL) {
        return NULL;
    }
    stack->capacity = STACK_INITIAL_CAPACITY;
    stack->elements = malloc(sizeof(*stack->elements) * stack->capacity);
    if (stack->elements == NULL) {
        free(stack);
        return NULL;
    }
    stack->size = 0;

    return stack;
}
void stack_destroy(Stack *stack)
{
    if (stack == NULL) {
        return;
    }
    free(stack->elements);
    free(stack);
}
bool stack_push(Stack *stack, StackElement data)
{
    if (stack == NULL) {
        return false;
    }
    if (stack->size >= stack->capacity) {
        size_t new_capacity = stack->capacity * 2;

        StackElement *new_data = realloc(stack->elements, sizeof(*new_data) * new_capacity);
        if (new_data == NULL) {
            return false;
        }
        stack->elements = new_data;
        stack->capacity = new_capacity;
    }
    stack->elements[stack->size] = data;
    stack->size++;

    return true;
}
bool stack_pop(Stack *stack, StackElement *data)
{
    if (stak_is_empty(stack) || data == NULL) {
        return false;
    }
    stack->size--;
    *data = stack->elements[stack->size];

    return true;
}
bool stack_peek(Stack *stack, StackElement *data)
{
    if (stak_is_empty(stack) || data == NULL) {
        return false;
    }
    *data = stack->elements[stack->size - 1];

    return true;
}
size_t stack_size(Stack *stack)
{
    return stack != NULL ? stack->size : 0;
}
bool stak_is_empty(Stack *stack)
{
    return stack == NULL || stack->size == 0;
}
