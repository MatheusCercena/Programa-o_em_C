//
// Created by user01 on 24/06/2026.
//

#ifndef SRC_ARRAYLIST_H
#define SRC_ARRAYLIST_H

typedef struct DynamicString DynamicString;

DynamicString* CreateDynamicString();
int addItem(DynamicString* arr, char item);
int addItems(DynamicString* arr, const char* items, int size_added);
int getItem(const DynamicString* arr, int position);
int getSize(const DynamicString* arr);
void destruct(DynamicString* arr);

#endif //SRC_ARRAYLIST_H

