#include "list.h"

LinkList *CreateList(void)
{
	LinkList *list = (LinkList*) calloc(1, sizeof(LinkList) );
	// init link list
	list->head = NULL;
	list->tail = NULL;
	list->len = 0;
	// printf("DBG: list p =%p\n", list);
	return list;
}

void DestroyList(LinkList *list)
{
	//free every node in list

	ListNode* node = list->head;
	for(node = list->head; node != NULL; node = node->next)
	{
		if(node->prev)
		{			
			free(node->prev);
		}
	}
	free(list->tail);
	// free(node);
	//free list
	free(list);
	printf("Destroy list and done\n");
	
}

void PushToHead(LinkList *list, char *val)
{
	ListNode *node = calloc(1, sizeof(ListNode));
	strcpy(node->ch_val, val);
	if(list->len == 0) //empty list
	{
		list->head = node;
		list->tail = node;
		list->len++;
		node->next = NULL;
		node->prev = NULL;
	}
	else
	{
		node->next = list->head;
		node->prev = NULL;
		list->head->prev = node;
		list->head = node;
		list->len++;
	}
}

void PushToTail(LinkList *list, char *val)
{
	ListNode *node = calloc(1, sizeof(ListNode));
	strcpy(node->ch_val, val);
	if(list->len == 0) //empty list
	{
		list->head = node;
		list->tail = node;
		list->len++;
		node->next = NULL;
		node->prev = NULL;
	}
	else
	{
		node->next = NULL;
		node->prev = list->tail;
		list->tail->next = node;
		list->tail = node;
		list->len++;
	}
}

void ShmList(LinkList *list)
{
	ListNode *node = list->head;
	printf("[Shm List] list addr: %p, len: %d\n", list, list->len);
	printf("head: %p, tail: %p\n", list->head, list->tail);
	if(list->len == 0) { printf("The list is empty\n"); }
	else
	{
		printf("List len is %d, val is: ", list->len);
		for ( node = list->head; node != NULL; node = node->next)
		{
			printf("%s, ", node->ch_val);
		}
		printf("\n");
		
	}
}

/****
* 2025.11.03,  take list head val out
* 2025.11.04,  cancel take out char* val, free node at last
  */
// char *PopHead(LinkList *list, char *pop_val)
void PopHead(LinkList *list)
{
	char *pop_val = NULL;
	ListNode *node = list->head;

	if(list->len == 0) //empty list
	{
		printf("empty list, can not pop\n");
	}
	else
	{
		// pop_val = list->head->ch_val;
		pop_val = node->ch_val;
		node->next->prev = NULL;
		// free(list->head);
		list->head = node->next;
		
		list->len--;
	}

	printf("remove val: %s\n", pop_val);
	free(node);
}

/********
  * 2025.11.04, create
  */
void PopTail(LinkList *list)
{
	char *pop_val = NULL;
	ListNode *node = list->tail;

	if(list->len == 0) //empty list
	{
		printf("empty list, can not pop\n");
	}
	else
	{
		pop_val = node->ch_val;
		node->prev->next = NULL;
		list->tail = node->prev;
		
		list->len--;
	}

	printf("remove val: %s\n", pop_val);
	free(node);
}
