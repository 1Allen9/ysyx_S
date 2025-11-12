#ifndef __LIST_H__
#define __LIST_H__

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dbg.h"

typedef struct Node {
	struct Node *prev;
	struct Node *next;
	char ch_val[50];
}ListNode;

typedef struct LinkList {
	ListNode *head;
	ListNode *tail;
	int len;
}LinkList;

LinkList *CreateList(void);
void DestroyList(LinkList *list);
void PushToHead(LinkList *list, char *val);
void PushToTail(LinkList *list, char *val);
// char *PopHead(LinkList *list);
void PopHead(LinkList *list);
// char *PopHead(LinkList *list, char *pop_val);
void PopTail(LinkList *list);
int SearchValue(LinkList *list, char *val);
void SearchIndex(LinkList *list, int idx);
void CopyList(LinkList *list_src, LinkList *list_des);
LinkList *SplitList(LinkList *list, int idx);
void ShmList(LinkList *list);

#define LIST_FOREACH(L, S, M, V) ListNode *_node = NULL; \
	ListNode *V = NULL; \
	for(V = _node = L->S; _node != NULL; V = _node = node->M)

#endif

