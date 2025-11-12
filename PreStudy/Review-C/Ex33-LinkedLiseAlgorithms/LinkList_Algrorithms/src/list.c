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
	CHK_MEM(node);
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
	CHK_MEM(node);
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

/*****
 * 2025.11.06
 * Name: 
 * Param:
 * Description: search link-list value, if found, return value index
 * 				if not found, return 
 * Return: int idx
 */
int SearchValue(LinkList *list, char *val)
{
	int idx = 0;
	ListNode *node = list->head;
	
	//if list not exist/ empty list
	if(!list) { printf("List not existed!\n"); return idx;}
	if(list->len == 0) { printf("List is empty!\n"); return idx;}

	//if list existed
	for(node = list->head; node != NULL; node = node->next)
	{
		if(strcmp(val, node->ch_val) == 0) //found val
		{
			return idx;
		}
		else
		{
			idx++;
		}
	}

	if(idx == list->len) 
	{
		printf("Not found %s in the list\n", val);
		return 0;
	}

	return idx;
}

/****************
 * 2025.11.06
 * Name: SearchIndex(LinkList *list, int idx)
 * Param: LinkList *list: link list be searched
 * 		  int idx: search index
 * description: display No.idx value of the link list
 * Return: none
 * 
 */
void SearchIndex(LinkList *list, int idx)
{
	//if list not exist/ empty list
	if(!list) { printf("[ERROR]: List not existed!\n"); return;}
	if(list->len == 0) { printf("[ERROR]: List is empty!\n"); return;}
	if(idx >= list->len) 
	{ 
		printf("[ERROR]: list len is %d, idx %d overflow!\n", list->len, idx); 
		return;
	}
	int l = 0;
	ListNode *node = list->head;

	for(l = 0; l < idx; l++)
	{
		node = node->next;
	}
	printf("No.%d val is %s\n", idx, node->ch_val);

}


/****************
 * 2025.11.06
 * Name: LinkList *SplitList(LinkList *list, int idx)
 * Param: LinkList *list: link list be splited
 * 		  int idx: split index, new list' head node, ori list's NO.idx node
 * description: split list by idx
 * Return: new splited list
 * 2025.11.10: update, add ori list len update code
 */
LinkList *SplitList(LinkList *list, int idx)
{
	if(!list) { printf("[ERROR]: list not exist!\n"); return NULL;}
	if(list->len == 0) { printf("[ERROR]: list is empty!\n"); return NULL;}
	if(idx >= list->len)
	{ 
		printf("[ERROR]: list len is %d, idx %d overflow!\n", list->len, idx); 
		return NULL;
	}

	if(idx == 0)
	{
		printf("Still a whold link-list, no need to split\n");
		return NULL;
	}


	LinkList *sp_list = calloc(1, sizeof(LinkList));
	if(!sp_list) { printf("[ERROR]: No room for split list\n"); return NULL;}
	ListNode *node = list->head;

	int l = 0;
	// for(l = 0; l < idx; l++)
	while(l < idx)
	{
		node = node->next;
		l++;
	}

	
	sp_list->head = node; //sp list head node
	sp_list->tail = list->tail;//sp list tail node = ori list tail node
	sp_list->len = list->len - idx;
	
	node->prev->next = NULL; // ori list tail node
	list->tail = node->prev;
	node->prev = NULL;
	list->len = l; // update ori list->len 
	
	return sp_list;
}


/***********
 * 2025.11.10
 * Name: void CopyList(LinkList *list_src, LinkList *list_des)
 * Param: LinkList *list_src: ori list,
 * 		  LinkList *list_des: new copy list
 * Description: copy list_src to list_des, create new room for list_des
 * Return: none
 * 
 */

void CopyList(LinkList *list_src, LinkList *list_des)
{
	if(!list_des) {printf("[ERROR]: list_des addr is NULL\n"); return;}
	ListNode *node = list_src->head;
	for(node = list_src->head; node != NULL; node = node->next)
	{
		PushToTail(list_des, node->ch_val);
	}
}

