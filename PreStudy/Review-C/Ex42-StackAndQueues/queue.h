#ifndef __QUEUE_H__
#define __QUEUE_H__

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

typedef struct Queue
{
	void *value;
	struct Queue* next;
	struct Queue* head;
	struct Queue* tail;
}Queue;


Queue *Queue_create()
{
	Queue *queue = NULL;
	queue = (Queue*) malloc(sizeof(Queue));
	queue->head = NULL;
	queue->tail = NULL;
	if( queue == NULL) {printf("no room for queue_create\n"); return NULL;}
	return queue;
}

void Queue_destroy(Queue *queue)
{
	if( queue == NULL)
	{
		printf("empty queue, don't need to destroy\n");
	}
	
	Queue *tmp = NULL;
	Queue *front = NULL;
	for(front = queue->head; front != NULL; )
	{
		tmp = front;
		front = front->next;
		free(tmp);
	}

}

void Queue_send(Queue *queue, char *cVal)
{
	Queue *node = (Queue *)malloc(sizeof(Queue));
	if( node == NULL) {printf("no room for new queue\n"); return ;}

	node->value = cVal;
	node->next = NULL;
	//empty queue
	if( queue->head == NULL)
	{
		queue->head = node;
		queue->tail = node;
	}
	queue->tail->next = node;
	queue->tail = node;

}

int Queue_count(Queue *queue)
{
	int cnt = 0;
	if(queue == NULL) return 0;
	Queue *front = queue->head;
	for(front = queue->head; front != NULL; front = front->next)
	{
		cnt++;
	}
	return cnt;
}

char* Queue_peek(Queue *queue)
{
	return (char*)queue->head->value;
}

char* Queue_recv(Queue *queue)
{
	if( queue->head == NULL) return NULL;//empty queue
	Queue *front = queue->head;
	char *val = front->value;
	queue->head = front->next;
	free(front);
	return val;
}

#define QUEUE_FOREACH(queue, cur)\
	Queue *cur = NULL;\
	for(cur = queue->head; cur != NULL; cur = cur->next)
#endif

