#include "list.h"
#include <stdlib.h>
#include "debug.h"

/****
  */
LinkList *List_create()
{
	LinkList *list = calloc(1, sizeof(LinkList));
	if(list != NULL)
	{
		printf("Create list pass\n");
	}
	else
	{
		printf("Create list error, get a NULL mem\n");
	}
	return list;
}

/*****
  */
void Insert_StrNode_to_Head(LinkList *list, char *s)
{
	ListNode *node = calloc(1, sizeof(ListNode));
	db_chk_null(node);
	strcpy(node->str_val, s);

	if(list->cnt == 0)
	{
		list->head = node;
		list->tail = node;
		node->prev = NULL;
		node->next = NULL;
	}
	else
	{
		list->head->prev = node;
		node->prev = NULL;
		node->next = list->head;
		list->head = node;
	}
	list->cnt++;
}

/*****
  */
void Insert_StrNode_to_Tail(LinkList *list, char *s)
{
	ListNode *node = calloc(1, sizeof(ListNode));
	strcpy(node->str_val, s);
	// printf("DBG: args:%s, str_val:%s\n", s, node->str_val);
	if(list->cnt == 0)
	{
		list->head = node;
		list->tail = node;
		node->prev = NULL;
		node->next = NULL;
	}
	else
	{
		list->tail->next = node;
		node->prev = list->tail;
		node->next = NULL;
		list->tail = node;
	}

	list->cnt++;
}
/*****
  * default insert num node to list
  */
void Insert_Node_to_Head(LinkList *list, int num)
{
	ListNode *node = calloc(1, sizeof(ListNode));
	db_chk_null(node);
	node->num = num;
	if(list->cnt == 0)
	{
		list->head = node;
		list->tail = node;
		node->prev = NULL;
		node->next = NULL;
	}
	else
	{
		list->head->prev = node;
		node->prev = NULL;
		node->next = list->head;
		list->head = node;
	}
	list->cnt++;
}

/*****
  * default insert num node to list
  */
void Insert_Node_to_Tail(LinkList *list, int num)
{
	ListNode *node = calloc(1, sizeof(ListNode));
	node->num = num;

	if(list->cnt == 0)
	{
		list->head = node;
		list->tail = node;
		node->prev = NULL;
		node->next = NULL;
	}
	else
	{
		list->tail->next = node;
		node->prev = list->tail;
		node->next = NULL;
		list->tail = node;
	}

	list->cnt++;
}

void Print_LinkList_TailtoHead(LinkList *list)
{
	printf("---- print list tail to head ----\n");
	if(list->cnt == 0) {printf("The list is emtpy\n");}
	else
	{
		ListNode *cur_node = list->tail;
		printf("node num val:");
		for(cur_node = list->tail;cur_node != NULL; cur_node = cur_node->prev)
		{
			printf(" %d", cur_node->num);
			printf("node str_val: %s\n", cur_node->str_val);
		}
		printf("\n");
		printf("node str val:");
		for(cur_node = list->tail;cur_node != NULL; cur_node = cur_node->prev)
		{
			printf(" %s", cur_node->str_val);
		}
		printf("\n");
	}
}
void Print_LinkList_HeadtoTail(LinkList *list)
{
	printf("---- print list head to tail ----\n");
	if(list->cnt == 0) {printf("The list is emtpy\n");}
	else
	{
		ListNode *cur_node = list->head;
		
		for(cur_node = list->head; cur_node != NULL; cur_node = cur_node->next)
		{
			printf(" %d", cur_node->num);
		}
		printf("\n");
		printf("node str val:");
		for(cur_node = list->head; cur_node != NULL; cur_node = cur_node->next)
		{
			printf(" %s", cur_node->str_val);
		}
		printf("\n");
	}
}

//ListNode *List_rm_tail(LinkList *list)
int List_rm_tail(LinkList *list)
{
	//ListNode *node = NULL;//calloc(1, sizeof(ListNode));
	int num;
	db_chk_null(list);
	//db_chk_null(node);

	if(list == NULL)
	{
		printf("err list\n");
		return 0;
	}

	if(list->cnt == 0)
	{
		printf("empty list, not remove tail node\n");
		return 0;
	}
	else
	{
		//node = list->tail;
		num = list->tail->num;
		list->tail = list->tail->prev;
		list->cnt--;
		free(list->tail->next);
		list->tail->next = NULL;
	}
	//return node;
	return num;
}

int List_rm_head(LinkList *list)
{
	//ListNode *node = NULL;//calloc(1, sizeof(ListNode));
	db_chk_null(list);
	int num;

	if(list == NULL)
	{
		printf("err list\n");
		return 0;
	}

	if(list->cnt == 0)
	{
		printf("empty list, not remove head node\n");
		return 0;
	}
	else
	{
		//node = list->head;
		num = list->head->num;
		list->head = list->head->next;
		list->cnt--;
		free(list->head->prev);
		list->head->prev = NULL;
	}
	return num;
}

void List_destroy(LinkList *list)
{
	db_chk_null(list);
	if(list == NULL) {return;}

	ListNode *cur_node = list->head;
	for(cur_node = list->head; cur_node != NULL; cur_node = cur_node->next)
	{
		//free(cur_node);
		if(cur_node->prev != NULL) free(cur_node->prev);
	}
	free(list->tail);
	free(list);
}

void Check_Node_info(ListNode *node)
{
	printf("prev node: %p\n", node->prev);
	printf("next node: %p\n", node->next);
	printf("num val: %d\n", node->num);
	printf("str val: %s\n", node->str_val);
}

void Check_List_info(LinkList *list)
{
	db_chk_null(list);
	printf("==== list info ====\n");
	if(list->cnt == 0) 
	{
		printf("An empty list\n");
		return;
	}

	printf("list->head val: %d, %s\n", list->head->num, list->head->str_val);
	printf("list->tail val: %d, %s\n", list->tail->num, list->head->str_val);
	printf("list->cnt: %d\n", list->cnt);
}

/*****
* idx count start from 0: 0=head node, list->cnt-1=tail node
  */
int List_rm_index(LinkList *list, int idx)
{
	db_chk_null(list);
	int num;//rm val
	if(idx < 0) {printf("idx:%d err, should > 0\n", idx); return 0;}

	if(idx == 0)
	{
		List_rm_head(list);
	}
	else if(idx == list->cnt - 1)
	{
		List_rm_tail(list);
	}
	else
	{
		int i = 0;
		ListNode *node = list->head;
		while( i != idx )
		{
			node = node->next;
			i++;
		}
		num = node->num;
		node->prev->next = node->next;
		node->next->prev = node->prev;
		free(node);
		list->cnt--;
	}
	return num;
}

/*****
  * idx start from 0
  * retrun num value
  */
int List_find_index(LinkList *list, int idx)
{
	db_chk_null(list);
	db_chk_lt_zero(idx);

	if(idx == 0)
	{
		return list->head->num;
	}
	else if(idx == list->cnt - 1)
	{
		return list->tail->num;
	}
	else
	{
		int i = 0;
		ListNode *node = list->head;
		while( i != idx )
		{
			node = node->next;
			i++;
		}
		return node->num;
	}
}

/******
  * idx start from 0
  * return node address
  */
ListNode *List_search_by_index(LinkList *list, int idx)
{
	db_chk_null(list);
	db_chk_lt_zero(idx);

	if(list->cnt <= 0) { printf("invalid list\n"); return NULL;}
	// Print_LinkList_HeadtoTail(list);

	ListNode *node = list->head;
	int i = 0;
	// printf("i:%d -> ",i);
	while( i != idx)
	{
		node = node->next;
		// printf(" >[next node]< ");
		i++;
		// printf("search_by_idx, i=%d, idx=%d\n", i, idx);
	}
	// printf("\n");
	return node;
}


LinkList *List_copy(LinkList *list)
{
	db_chk_null(list);

	printf("==== copy a list ====\n");
	LinkList *new_list = List_create();
	ListNode *node = NULL;
	for(node = list->head; node != NULL; node = node->next)
	{
		Insert_Node_to_Tail(new_list, node->num);
	}

	return new_list;
}

/*****
  * break the ori linklist
  * create a new linklist to record the second half
  * idx is the second half list's head node idx
  */
LinkList *List_split(LinkList *list, int idx)
{
	db_chk_null(list);
	db_chk_lt_zero(idx);

	printf("==== list split ====\n");

	if(list->cnt <= 1)
	{
		printf("List can not be splited, len less than 1\n");
		return NULL;
	}

	LinkList *list2 = List_create();
	ListNode *node = list->head;

	int i = 0;
	while( i != idx)
	{
		node = node->next;
		i++;
	}
	list2->head = node;
	list2->tail = list->tail;
	list->tail = node->prev;

	list->tail->next = NULL;
	list2->head->prev = NULL;

	list2->cnt = list->cnt - idx;
	list->cnt = idx;

	return list2;
}

/*****
  * list2 append to list1
  */
LinkList *List_connect(LinkList *list1, LinkList *list2)
{
	db_chk_null(list1);
	db_chk_null(list2);
	if(list1 == list2)
	{
		printf("Can not connect the same Linklist\n");
		return NULL;
	}

	printf(">>>> list connect ====\n");

	LinkList *list_conn = List_create();
	list1->tail->next = list2->head;
	list2->head->prev = list1->tail;
	list_conn->head = list1->head;
	list_conn->tail = list2->tail;
	list_conn->cnt = list1->cnt + list2->cnt;

	// List_destroy(list1);
	// List_destroy(list2);

	// free only LinkList, keep ListNode
	free(list1);
	free(list2);


	return list_conn;
}

/*****
  * copy node2 to node1
  */
void ListNode_valcopy(ListNode *node1, ListNode *node2)
{
	node1->num = node2->num;
	strcpy(node1->str_val , node2->str_val);

}

//only swap value
void ListNode_Swap(ListNode *node1, ListNode *node2)
{
	db_chk_null(node1);
	db_chk_null(node2);
	if(node1 == NULL) {printf("[list node swap]node1 is NULL, err node\n"); return;}
	if(node2 == NULL) {printf("[list node swap]node2 is NULL, err node\n"); return;}

	// swap node
	ListNode *tmp_node = calloc(1, sizeof(ListNode));
	db_chk_null(tmp_node);

	ListNode_valcopy(tmp_node, node1);
	ListNode_valcopy(node1, node2);
	ListNode_valcopy(node2, tmp_node);

	free(tmp_node);
}
