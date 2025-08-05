#ifndef __LISTALGO_H__
#define __LISTALGO_H__

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "list.h"


#define INC_SORT -1
#define DEC_SORT  1
#define NUM_SORT  1
#define STR_SORT  2

void List_boubble_sort(LinkList *list, int sort_mode, int cmp_mode);
#endif

