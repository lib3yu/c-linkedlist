/**
  ******************************************************************************
  * File Name          : linkedlist.h
  * Description        : Header for linkedlist
  ******************************************************************************
  * @attention
  *
  * Copyright (c) lib3yu(neon).
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
***/
#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>
#include <string.h>
#include <stddef.h>

/* Public define 0 -----------------------------------------------------------*/
/* Public macro 0 ------------------------------------------------------------*/
/* Public typedef ------------------------------------------------------------*/

typedef struct ListElement {
	struct ListElement *prev;
	struct ListElement *next;
	void   *content;
} ListElement;

typedef struct {
    ListElement *first;
    ListElement *end;
    int count;
    int capacity;
} List;

/* Public variables ----------------------------------------------------------*/
/* Public define 1 -----------------------------------------------------------*/
/* Public macro 1 ------------------------------------------------------------*/
/* Public variables ----------------------------------------------------------*/
/* Inline functions 1 --------------------------------------------------------*/
/* Public function prototypes ------------------------------------------------*/
void  List_Zero(List *);
List *List_Initialize(int capacity);
void  List_Free(List *aList);
void  List_FreeNoContent(List *aList);
void  List_Empty(List *aList);
int   List_Remove(List *aList, void *content);
int   List_RemoveItem(List *aList, void *content, int(*callback)(const void*, const void*));
int   List_RemoveHead(List *aList);
int   List_Detach(List *aList, ListElement *element);
int   List_DetachItem(List *aList, void *content, int(*callback)(const void*, const void*));
void *List_DetachHead(List *aList);
void *List_PopHead(List *aList);
void *List_PopTail(List *aList);
void  List_AppendNoMalloc(List *aList, void *content, ListElement* newel, size_t size);

ListElement* List_Append(List *aList, void *content, size_t size);
ListElement* List_Insert(List *aList, void *content, size_t size, ListElement* index);
ListElement* List_NextElement(List *aList, ListElement **pos);
ListElement* List_PrevElement(List *aList, ListElement **pos);
ListElement* List_Find(List *aList, void *content);
ListElement* List_FindItem(List *aList, void *content, int(*callback)(const void*, const void*));

int intcompare(const void *a, const void *b);
int strcompare(const void *a, const void *b);

/* Inline functions 2 --------------------------------------------------------*/
/* Public define 2 -----------------------------------------------------------*/
/* Public macro 2 ------------------------------------------------------------*/


#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* LINKEDLIST_H */

