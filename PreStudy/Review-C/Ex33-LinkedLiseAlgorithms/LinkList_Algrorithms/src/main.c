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
	DestroyList(list);
	// printf("DBG: after destroy, list p=%p\n", list);
	return 0;
}
