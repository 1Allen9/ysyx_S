#ifndef __SORT_H__
#define __SORT_H__

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SORT 	 1
#define NOT_SORT 0


int AscendingWay(int a, int b);
int DscendingWay(int a, int b);
int RandomWay(int a, int b);
void BubbleSort(int num[], int cnt, int (*sort_way)(int, int));
void ShowNumSeq(int num[], int len);
void MergeSort(int num[],int start, int end, int(*sort_way)(int , int));


#endif

