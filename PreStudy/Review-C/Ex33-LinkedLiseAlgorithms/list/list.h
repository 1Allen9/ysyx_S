#ifndef __LIST_H__
#define __LIST_H__

#include <stdio.h>
#include <string.h>

typedef struct Node
{
	struct Node *prev;
	struct Node *next;
	int num;
	char str_val[50];
}ListNode;

typedef struct LinkList
{
	ListNode *head;
	ListNode *tail;
	int cnt;
}LinkList;

LinkList *List_create();
void Insert_Node_to_Head(LinkList *list, int num);
void Insert_Node_to_Tail(LinkList *list, int num);
void Print_LinkList_HeadtoTail(LinkList *list);
void Print_LinkList_TailtoHead(LinkList *list);
// ListNode *List_rm_head(LinkList *list);
// ListNode *List_rm_tail(LinkList *list);
int List_rm_tail(LinkList *list);
int List_rm_head(LinkList *list);
int List_rm_index(LinkList *list, int idx);
void List_destroy(LinkList *list);
void Check_List_info(LinkList *list);
int List_find_index(LinkList *list, int idx);
LinkList *List_copy(LinkList *list);
LinkList *List_split(LinkList *list, int idx);
LinkList *List_connect(LinkList *list1, LinkList *list2);
void Insert_StrNode_to_Head(LinkList *list, char *s);
void Insert_StrNode_to_Tail(LinkList *list, char *s);
void ListNode_valcopy(ListNode *node1, ListNode *node2);
void ListNode_Swap(ListNode *node1, ListNode *node2);
ListNode *List_search_by_index(LinkList *list, int idx);


#endif

