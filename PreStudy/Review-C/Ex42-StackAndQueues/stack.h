#ifndef __STACK_H__
#define __STACK_H__

#include <stdio.h>
#include <stdlib.h>

typedef struct Stack
{
	void *value;
	struct Stack *next;
}Stack;

Stack *Stack_create()
{
	Stack *stack = (Stack *)malloc(sizeof(Stack));
	stack->value = NULL;
	stack->next = NULL;
	return stack;
}

void Stack_destroy(Stack *stack)
{
	Stack *top = NULL;
	top = stack->next;
	Stack *tmp = NULL;
	// if(!top) return;
	for(top = stack->next; top != NULL; )
	{
		tmp = top;
		top = top->next;
		free(tmp);
	}
}

void Stack_push(Stack *stack, char *cValue)
{
	Stack *node = (Stack *)malloc(sizeof(Stack) );
	node->value = cValue;
	if(!(stack->next)) //stack is empty
	{
		stack->next = node; // save top to ->next
		node->next = NULL;
	}
	else
	{
		node->next = stack->next;
		stack->next = node;
	}
}

char *Stack_pop(Stack *stack)
{
	Stack *old_top = NULL;
	Stack *new_top = NULL;
	char* value = NULL;

	old_top = stack->next;
	new_top = old_top->next;
	value = old_top->value;
	stack->next = new_top;

	free(old_top);
	return value;
}

char *Stack_peek(Stack *stack)
{
	return (char*)stack->next->value;
}

int Stack_count(Stack *stack)
{
	int count = 0;
	Stack *s = NULL;
	s = stack->next;
	for(s = stack->next; s != NULL; s = s->next)
	{
		count++;
	}

	return count;
}

#define STACK_FOREACH(stack, cur) \
	Stack *cur = NULL;\
	for(cur = stack->next; cur != NULL; cur = cur->next)

#endif

