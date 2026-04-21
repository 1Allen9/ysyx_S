#include "sort.h"


int main(int argc, char *argv[])
{
	printf("----- main test start -----\n");
	int arr[5] = {1, 6, 3, 7, 8};
	int len = sizeof(arr) / sizeof(arr[0]);
	printf(">>>> before sort ----\n");
	
	ShowNumSeq(arr, len);
	
/*
	BubbleSort(arr, 5, AscendingWay);
	printf(">>>> after ascending sort ----\n");
	ShowNumSeq(arr, len);

	BubbleSort(arr, 5, DscendingWay);
	printf(">>>> after DscendingWay sort ----\n");
	ShowNumSeq(arr, len);

	BubbleSort(arr, 5, RandomWay);
	printf(">>>> after RandomWay sort ----\n");
	ShowNumSeq(arr, len);
*/
	printf("----- merge sort test Asending -----\n");
	MergeSort(arr, 0, len-1, AscendingWay);
	ShowNumSeq(arr, len);

	printf("----- merge sort test DscendingWay -----\n");
	MergeSort(arr, 0, len-1, DscendingWay);
	ShowNumSeq(arr, len);

	printf("----- merge sort test Random -----\n");
	MergeSort(arr, 0, len-1, RandomWay);
	ShowNumSeq(arr, len);
	printf("----- main test end -----\n");
	return 0;
}
