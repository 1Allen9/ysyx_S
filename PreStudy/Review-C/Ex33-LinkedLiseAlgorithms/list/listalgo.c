#include "listalgo.h"
#include "list.h"
#include "debug.h"

int Is_List_Sorted(LinkList *list, int sort_mode, int cmp_mode)
{
	ListNode *node = list->head;
	for(node = list->head; node->next != NULL; node = node->next)
	{
		if( is_sorted(node, node->next, sort_mode, cmp_mode) > 0)
		{
			if(cmp_mode == STR_SORT)
			printf("list unfinished sorted, [%s, %s]\n", node->str_val, node->next->str_val);
			if(cmp_mode == NUM_SORT)
			printf("list unfinished sorted, [%d, %d]\n", node->num, node->next->num);
			return 0;
		}
	}

	printf("list is sorted, OK\n");
	return 1;
}

int is_sorted(ListNode *node1, ListNode *node2, int sort_mode, int cmp_mode)
{
	int res = 0;
	
	switch(cmp_mode)
	{
		case NUM_SORT:
			res = (node1->num - node2->num) * sort_mode;

		break;

		case STR_SORT:
			res = strcmp(node1->str_val, node2->str_val) * -1 * sort_mode;
		break;

		default: printf("cmp_mode err\n"); break;

	}

	//printf("%d \n", res);
	//printf(" node1: %d, %s;   node2: %d, %s\n", node1->num, node1->str_val, node2->num, node2->str_val);
	return res;
}

void List_boubble_sort(LinkList *list, int sort_mode, int cmp_mode)
{
	ListNode *cur_node = list->head;
	ListNode *cmp_node = list->head->next;

	for(cur_node = list->head; cur_node->next != NULL; cur_node = cur_node->next)
	{
		for(cmp_node = cur_node->next; cmp_node != NULL; cmp_node = cmp_node->next)
		{

			// if unsorted
			if(is_sorted(cur_node, cmp_node, sort_mode, cmp_mode) > 0)
			{
				ListNode_Swap(cur_node, cmp_node);
			}
		}

	}


}

void MergeInsertToListTail(LinkList *list, ListNode *node, int cmp_mode)
{
	switch(cmp_mode)
	{
		case NUM_SORT:
			Insert_Node_to_Tail(list, node->num);
		break;

		case STR_SORT:
			Insert_StrNode_to_Tail(list, node->str_val);
		break;

		default:
			printf("err cmp_mode\n");
		break;
	}
}

/// @brief copy node value to list no.idx list_node
/// @param list target list
/// @param node src node 
/// @param idx target node number in list
void SetValueToOriLinkList(LinkList *list, ListNode *node, int idx)
{
	ListNode *ori_node = List_search_by_index(list, idx);
	ori_node->num = node->num;
	strcpy(ori_node->str_val, node->str_val);
}
	
void CopyNodeVal(ListNode *des_node, ListNode *src_node)
{

	des_node->num = src_node->num;
	strcpy(des_node->str_val, src_node->str_val);
}

void ShowListByIndex(LinkList *list, int st, int sp)
{
	db_chk_null(list);
	if(list->cnt <= 0) { printf("err length of list\n"); return; }

	int st_idx = 0;
	ListNode *node = list->head;
	while( st_idx != st)
	{
		node = node->next;
		st_idx++;
	}

	int sp_idx = st;
	while( sp_idx <= sp)
	{
		printf("[%d, %s] ", node->num, node->str_val);
		node = node->next;
		sp_idx++;
	}
	printf("\n");
}


//LinkList *List_merge_sort_merge(LinkList *list, int st, int mid, int sp, int sort_mode, int cmp_mode)
///////  ori merge  ////////
#if 0
void List_merge_sort_merge(LinkList *list, int st, int mid, int sp, int sort_mode, int cmp_mode)
{
	//LinkList *merge_list = List_create();
	//db_chk_null(merge_list);
	db_chk_null(list);

	LinkList *l_left = List_create();
	LinkList *l_right = List_create();
	db_chk_null(l_left);
	db_chk_null(l_right);

	int i1 = st, i2 = mid + 1;
	int list_set_idx = st;

	int l = 0;
	for(l = 0; l < (mid - st + 1); l++)
	{
		Insert_Node_to_Tail(l_left, 9);
	}
	
	ListNode *node = List_search_by_index(list, st);
	l = 0;
	/******** copy source value to two unsorted part ********/
	// copy left note to LinkList l_left
	while(i1 <= mid)
	{
		SetValueToOriLinkList(l_left, node, l++);
		i1++;
		node = node->next;
	}

	int r = 0;
	// copy right note to LinkList l_right
	for(r = 0; r < (sp - (mid + 1) + 1); r++)
	{
		Insert_Node_to_Tail(l_right, 8);
	}
	r = 0;
	node = List_search_by_index(list, mid + 1);
	while( i2 <= sp )
	{
		SetValueToOriLinkList(l_right, node, r++);
		i2++;
		node = node->next;
	}

	ListNode *n1 = l_left->head;
	ListNode *n2 = l_right->head;
	i1 = st; i2 = mid + 1;

	while((i1 <= mid) && (i2 <= sp))
	{
		if(is_sorted(n1, n2, sort_mode, cmp_mode) > 0 )
		{
			SetValueToOriLinkList(list, n2, list_set_idx++);
			n2 = n2->next;
			//CopyNodeVal(n2, List_search_by_index(list, list_set_idx));
			i2++;
		}
		else
		{
			SetValueToOriLinkList(list, n1, list_set_idx++);
			n1 = n1->next;
			//CopyNodeVal(n1, List_search_by_index(list, list_set_idx));
			i1++;
		}
	}

	//printf("i1 %d, i2 %d\n", i1, i2);
	while(i1 <= mid)
	{
		SetValueToOriLinkList(list, n1, list_set_idx++);
		n1 = n1->next;
		//CopyNodeVal(n1, List_search_by_index(list, list_set_idx));
		i1++;
	}
	
	while(i2 <= sp)
	{
		SetValueToOriLinkList(list, n2, list_set_idx++);
		n2 = n2->next;
		//CopyNodeVal(n2, List_search_by_index(list, list_set_idx));
		i2++;
	}

	free(n1);
	free(n2);
	List_destroy(l_left);
	List_destroy(l_right);
	
//	return merge_list;
}
#endif
///////  advance merge, merge no more create list  ////////
#if 1
void List_merge_sort_merge(LinkList *list, int st, int mid, int sp, int sort_mode, int cmp_mode)
{
	db_chk_null(list);

	int i1 = st, i2 = mid + 1;

	// int l = 0;
	// int r = 0;
	// l = 0;
	// printf("Merge idx = st;%d, mid:%d, sp:%d\n", st, mid, sp);
	ListNode *tmp_node = calloc(1, sizeof(ListNode));

	i1 = st; i2 = mid + 1;

	ListNode *n1 = List_search_by_index(list, i1);
	ListNode *n2 = List_search_by_index(list, i2);

	// ListNode *pre_n = NULL;
	while((i1 <= mid) && (i2 <= sp))
	{
		n1 = List_search_by_index(list, i1);
		// printf("[>>>>] search n1 done\n");
		n2 = List_search_by_index(list, i2);
		// printf("[>>>>] search n2 done\n");

		// l = i1; r = i2;
		if(is_sorted(n1, n2, sort_mode, cmp_mode) > 0 )
		{
			// printf("move n2 before n1\n");
			// tmp_node = n2;//all node value will be same
			tmp_node->num = n2->num;
			strcpy(tmp_node->str_val, n2->str_val);
			ListNode *cur = n2->prev;
			#if DBG
			printf("[init] n2, str:%s, tmp str:%s, cur str:%s, cur->next: %s\n", 
				n2->str_val, tmp_node->str_val, cur->str_val, cur->next->str_val);
			#endif
			//**** move n2 prve n1 ****/
			// move prev node val to next
			// until n1, switch position
			if(cur == n1)//only 2 node on two side
			{
				n2->num = cur->num;
				strcpy(n2->str_val, cur->str_val);
			}
			else
			{

				while(cur != n1)
				{
					cur->next->num = cur->num;
					strcpy(cur->next->str_val, cur->str_val);
					cur = cur->prev;//pointer move to prev
	
				}
				cur->next->num = cur->num;
				strcpy(cur->next->str_val, cur->str_val);
			}

			cur->num = tmp_node->num;
			strcpy(cur->str_val, tmp_node->str_val);
			
			i1++;
			i2++;
		}
		else
		{
			// printf("NOT move n1 and n2\n");
			i1++;
		}

	}

	free(tmp_node);
	// free(n1); ///// I am foolish
	// free(n2);
	
//	return merge_list;
}
#endif

void merge_sort_split(LinkList *list, int start, int stop, int sort_mode, int cmp_mode)
{
	db_chk_null(list);
	int mid = (start + stop) / 2;




	//if(start == mid) 
	if(start == stop) 
	{
		//printf("single element, stop split\n");
		return;
	}

#if 0
	printf("split idx = st:%d mid:%d sp:%d\n", start, mid, stop);
#endif
	merge_sort_split(list, start, mid, sort_mode, cmp_mode);
	// printf("split ids = st:%d mid:%d sp:%d\n", start, mid, stop);
	merge_sort_split(list, mid+1, stop, sort_mode, cmp_mode);

#if (DEG)
	int l = start;
	ListNode *n = List_search_by_index(list, l);
	printf("@@ st: %d, mid:%d, sp:%d\n", start, mid, stop);
	printf("#### first half:");
	while(l <= mid)
	{
		n = List_search_by_index(list, l);
		printf("[%d, %s] ", n->num, n->str_val );
		l++;
	}
	printf("\n");

	printf("#### second half:");
	l = mid + 1;
	while(l <= stop)
	{
		n = List_search_by_index(list, l);
		printf("%d, %s ", n->num, n->str_val );
		l++;
	}
	printf("\n");
#endif

	List_merge_sort_merge(list, start, mid, stop, sort_mode, cmp_mode);
	//Print_LinkList_HeadtoTail(list);
}


