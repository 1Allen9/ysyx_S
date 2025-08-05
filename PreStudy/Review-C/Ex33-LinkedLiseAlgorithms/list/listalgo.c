#include "listalgo.h"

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


void List_merge_sort(LinkList *list, int sort_mode, int cmp_mode)
{



}

