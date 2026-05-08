#ifndef __LISTALGO_H__
#define __LISTALGO_H__

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "list.h"


#define INC_SORT -1
#define DEC_SORT  1
#define NUM_SORT  1
#define STR_SORT  2

#define DEG   	  0

int is_sorted(ListNode *node1, ListNode *node2, int sort_mode, int cmp_mode);
int Is_List_Sorted(LinkList *list, int sort_mode, int cmp_mode);
void List_boubble_sort(LinkList *list, int sort_mode, int cmp_mode);
void merge_sort_split(LinkList *list, int start, int stop, int sort_mode, int cmp_mode);
void List_merge_sort_merge(LinkList *list, int st, int mid, int sp, int sort_mode, int cmp_mode);

#endif

