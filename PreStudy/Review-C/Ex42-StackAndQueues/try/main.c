#include <stdio.h>
#include <stdlib.h>

void Func1(int *a)
{
	int *b = malloc(sizeof(int));
	*b = 666;
	a = b;
	printf("p a:%p, b:%p,  val: a=%d, b=%d\n",a,b,*a,*b);
}

void TransVal(int *a)
{
	*a = 100;
}

int *g_num = NULL;
int trans_num = 0;

typedef struct NODE
{
	int value;
	// struct NODE *head;
	// struct NODE *tail;
	// struct NODE *pre;
	struct NODE *next;
}Node;

Node* List_create(void)
{
	Node *list = malloc(sizeof(Node));
	list->value = 0;
	list->next = NULL;
	return list;
}

void Insert_num(Node* list, int num)
{
	Node *node = malloc(sizeof(Node));
	node->value = num;
	node->next = NULL;
	printf(">>>> inster val:%d\n", num);
	//empty list
	if(!list->next)
	{
		printf("empty list\n");
		list->next = node;
	}
	else //
	{
		printf("not empty list\n");
		node->next = list->next;
		list->next = node;
	}

}

void main(void)
{
	printf("bf Func1 p g_num:%p\n",g_num);
	Func1(g_num);
	printf("af Func1 p g_num:%p, \n",g_num);
	// printf("af Func1 p g_num:%p, val:%d \n",g_num, *g_num);
	printf("bf Tranc num=%d\n", trans_num);
	TransVal(&trans_num);
	printf("af Tranc num=%d\n", trans_num);
	free(g_num);

	printf("-------------------\n");
	Node *top = NULL;
	top = List_create();
	Insert_num(top, 20);
	Insert_num(top, 2);
	Insert_num(top, 6);
	Node *tmp = NULL;
	for(tmp = top->next; tmp != NULL; tmp = tmp->next)
	{
		printf("top: %d\n", tmp->value);
	}
}
