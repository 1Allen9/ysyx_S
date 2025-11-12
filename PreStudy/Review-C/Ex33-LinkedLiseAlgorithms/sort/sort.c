#include "sort.h"



int AscendingWay(int a, int b)
{
	if(a > b) return SORT;
	else return NOT_SORT;
}

int DscendingWay(int a, int b)
{
	if(a < b) return SORT;
	else return NOT_SORT;
}


int RandomWay(int a, int b)
{
	if(a % b) return SORT;
	else return NOT_SORT;
}


void BubbleSort(int num[], int cnt, int (*sort_way)(int, int))
{
	int tmp = 0;
	int i = 0, j = 0;

	for(j = 0; j < cnt; j++)
	{
		// printf("i:%d, cnt-j:%d \n", i, cnt-j);
		// for(i = 0; i < cnt - 1; i++)
		// for(i = 0; i < cnt - j; i++)
		for(i = 0; i < cnt - j - 1; i++)
		{
			if(sort_way(num[i], num[i+1]))
			{
				tmp = num[i+1];
				num[i+1] = num[i];
				num[i] = tmp;
			}
		}
	}
	
}


void ShowNumSeq(int num[], int len)
{
	for(int i = 0; i < len; i++)
	{
		printf("%d ", num[i]);
	}
	printf("\n");

}