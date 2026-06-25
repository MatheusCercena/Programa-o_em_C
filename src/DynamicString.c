//
// Created by user01 on 24/06/2026.
//

#include "DynamicString.h"
#include <stdlib.h>

typedef struct DynamicString
{
    char* vector;
    int size;
    int capacity;
} DynamicString;

DynamicString* CreateDynamicString()
{
    DynamicString* arr = malloc(sizeof(DynamicString));
    if (arr == NULL) exit(1);
    arr->size = 0;
    arr->capacity = 2;
    arr->vector = malloc(sizeof(char)*arr->capacity);
    return arr;
}

int addItem(DynamicString* arr, const char item)
{
    if (arr->size == arr->capacity)
    {
        char* temp = realloc(arr->vector, sizeof(int)*arr->capacity * 2);
        if (temp == NULL) return -1;
        arr->vector = temp;
        arr->capacity *= 2;
    }
    arr->vector[arr->size] = item;
    arr->size += 1;
    return 0;
}

int addItems(DynamicString* arr, const char* items, const int size_added)
{
    if (arr->size == arr->capacity)
    {
        unsigned long new_capacity;
        if (size_added < arr->capacity)
        {
            new_capacity = sizeof(int)*arr->capacity * 2;
        } else
        {
            new_capacity = sizeof(int)*arr->capacity * 2 + size_added;
        };
        char* temp = realloc(arr->vector, new_capacity);
        if (temp == NULL) return -1;
        arr->vector = temp;
        arr->capacity *= 2;
    }
    for (int i = 0; i < size_added; i++)
    {
        arr->vector[arr->size] = items[i];
        arr->size += 1;
    }
    return 0;
}

int getItem(const DynamicString* arr, const int position)
{
    if (position >= arr->size) return -1;
    return arr->vector[position] ;
}

int getSize(const DynamicString* arr)
{
    return arr->size;
}

void destruct(DynamicString* arr)
{
    free(arr->vector);
    arr->vector = NULL;
    free(arr);
    arr = NULL;
}

