#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "list.h"
#include "autotest.h"
#include "listalgo.h"

// char *values[] = {"XXXX", "1234", "abcd", "xjvef", "NDSS"};
char *values[] = {"abbb", "bbcccc", "ddffff", "zzxxx", "jjkkkk"};
// char *values[] = {"eeeee", "ddddd", "ccccc", "bbbbb", "aaaaa"};

#define NUM_VALUES		5

int main(int argc, char *argv[])
{
	printf("This is main (test) \n");
	
#if 0
	LinkList *list = List_create();
	/*
	int i = 0;
	int n;
	for(i = 0; i < argc - 1; i++)
	{
		n = atoi(argv[i+1]);
		printf("%d, %s\n", n, argv[i+1]);
		Insert_Node_to_Head(list, n );
	}
	*/
	
	Insert_Node_to_Head(list, 1);
	Insert_Node_to_Head(list, 2);
	Insert_Node_to_Head(list, 3);
	Insert_Node_to_Head(list, 4);
	Insert_Node_to_Head(list, 5);

	Print_LinkList_HeadtoTail(list);
	Print_LinkList_TailtoHead(list);

	/* rm node as a *node, need free *node heap manually
	ListNode *pop = List_rm_tail(list);
	printf("tail num = %d\n", pop->num);
	Check_List_info(list);

	ListNode *shift = List_rm_head(list);
	printf("head num = %d\n", shift->num);
	Check_List_info(list);
	*/
	int pop = List_rm_tail(list);
	//printf("tail num = %d\n", pop);
	test_is_eq(pop, 1, "tail rm ");
	int h = List_rm_head(list);
	printf("head num = %d\n", h);

	Insert_Node_to_Tail(list, 10);
	Insert_Node_to_Tail(list, 20);
	Insert_Node_to_Tail(list, 30);
	Insert_Node_to_Tail(list, 40);
	Insert_Node_to_Tail(list, 50);

	Print_LinkList_HeadtoTail(list);
	int r = List_rm_index(list, 2);
	test_is_eq(2, r, " rm No.3 idx test");
	printf("No.3 val of list is: %d\n", List_find_index(list, 2) );
	printf("No.1 val of list is: %d\n", List_find_index(list, 0) );
	printf("last val of list is: %d\n", List_find_index(list, list->cnt-1) );
	// if remove node as a *node, need free heap manully
	//free(pop);
	//free(shift);
	LinkList *cp_list = List_copy(list);
	Print_LinkList_HeadtoTail(cp_list);

	LinkList *sp_list = List_split(list, 2);
	Check_List_info(sp_list);
	Check_List_info(list);
	Print_LinkList_HeadtoTail(sp_list);
	Print_LinkList_HeadtoTail(list);

	printf("[**** list connect test ****]\n");
	LinkList *conn_list = List_connect(list, cp_list);
	Check_List_info(conn_list);
	Print_LinkList_TailtoHead(conn_list);


	// List_destroy(list);
	// List_destroy(cp_list);
	List_destroy(sp_list);
	List_destroy(conn_list);
#endif
	LinkList *words = List_create();
	int i = 0;
	for(i = 0; i < NUM_VALUES; i++)
	{
		// printf("No.%d, str: %s\n",i, values[i]);
		Insert_StrNode_to_Tail(words, values[i]);
	}

	Print_LinkList_HeadtoTail(words);
	// printf("---- swap head & tail ----\n");
	// ListNode_Swap(words->head, words->tail);
	// Print_LinkList_HeadtoTail(words);

	// printf("---- boubbble sort test ----\n");
	// List_boubble_sort(words, INC_SORT, STR_SORT);
	// Print_LinkList_HeadtoTail(words);
	// List_boubble_sort(words, DEC_SORT, STR_SORT);
	// Print_LinkList_HeadtoTail(words);


	printf("======== merge sort test =========\n");
	//printf("No.%d idx str: %s\n", 2, List_search_by_index(words, 2)->str_val);
	merge_sort_split(words, 0, words->cnt - 1, INC_SORT, STR_SORT);
	Print_LinkList_HeadtoTail(words);
	merge_sort_split(words, 0, words->cnt - 1, DEC_SORT, STR_SORT);
	// List_merge_sort_merge(words, 0, 1, 2, DEC_SORT, STR_SORT);
	/*
	ListNode *n1 = List_search_by_index(words, 0);
	ListNode *n2 = List_search_by_index(words, 2);
	*/
	// printf("######## merge sort done\n");
	Print_LinkList_HeadtoTail(words);
	List_destroy(words);

	return 0;
}
