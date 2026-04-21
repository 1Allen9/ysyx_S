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

/*****
* 2025.11.17
* Name: Merge(int num[], int start, int end, int (*sort_way)(int, int))
* Param: int num[]:  number to be sorted
		 int start: first part beginning index, start with 0
		 int end: second part ending index
		 int *sort_way: sort way pointer func
* Description: Merge sort, Merge setp
* Return: none
*/
void Merge(int num[], int start, int end, int (*sort_way)(int, int))
{
	int l = 0;
	int r = 0;
	int mid = (start + end) / 2;

	int llen = mid - start + 1;
	int rlen = end - (mid+1) + 1;
	int left[llen];
	int right[rlen];
	int i = 0;

	l = start;
	r = mid + 1;
	// copy sorce value of two unsorted part
	for(i = 0; i < llen; i++)
	{
		left[i] = num[l];
		l++;
	}

	i = 0;
	for(i = 0; i < rlen; i++)
	{
		right[i] = num[r];
		r++;
	}

	// merge
	l = 0;
	r = 0;
	i = start;
	// while( (l < llen) || (r < rlen) )
	while( (l < llen) && (r < rlen) )
	{
		if(sort_way(left[l], right[r]))
		{
			num[i] = right[r];
			r++;
		}
		else
		{
			num[i] = left[l];
			l++;
		}
		i++;
	}

	//if left merge over
	if( l >= llen ) 
	{
		// if right left element to be merged
		while(r < rlen) 
		{
			num[i] = right[r];
			r++;
			i++;
		}
	}
	if(r >= rlen )
	{
		while(l < llen)
		{
			num[i] = left[l];
			l++;
			i++;
		}
	}
}

/*****
* 2025.11.17
* Name: MergeSort(int num[],int start, int end, int(*sort_way)(int , int))
* Param: int num[]:  number to be sorted
		 int start: first part beginning index, start with 0
		 int end: second part ending index
		 int *sort_way: sort way pointer func
* Description: Merge sort (int )
* Return: none
*/
void MergeSort(int num[],int start, int end, int(*sort_way)(int , int))
{
	int mid = (start + end) / 2; //index of first part num ending

	// printf("mg_srot dbg>>> : start: %d, mid: %d, end: %d\n", start, mid, end);
	if(mid >= end) //only one element
	{
		// printf("mg_srot dbg>>> only one element, return\n");
		return;
	}
	MergeSort(num, start, mid, sort_way);
	MergeSort(num, mid+1, end, sort_way);

	Merge(num, start, end, sort_way);

}
