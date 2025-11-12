#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "list.h"


int main(int argc, char *argv[])
{

	printf("this is main test\n");
	LinkList *list = CreateList();
	PushToHead(list, "1");
	PushToHead(list, "2");
	PushToHead(list, "3");
	PushToHead(list, "4");
	PushToTail(list, "A");
	PushToTail(list, "B");
	PushToTail(list, "c");
	PushToTail(list, "D");
	ShmList(list);
	PopHead(list);
	ShmList(list);
	PopTail(list);
	ShmList(list);
	// Sartch Func test
	int idx = 0;
	idx = SearchValue(list, "A");
	printf("found A at No.%d of the list\n", idx);
	idx = SearchValue(list, "6");
	SearchIndex(list, 6);
	SearchIndex(list, 2);
	SearchIndex(list, 0);
	
	printf("========  splist list test  =========\n");
	LinkList *list2 = SplitList(list, 2);
	ShmList(list2);
	ShmList(list);
	printf("========  copy list test  =========\n");
	LinkList *list_bk = CreateList();
	CopyList(list2, list_bk);
	ShmList(list_bk);

	DestroyList(list);
	DestroyList(list2);
	DestroyList(list_bk);
	
	// printf("DBG: after destroy, list p=%p\n", list);
	return 0;
}

