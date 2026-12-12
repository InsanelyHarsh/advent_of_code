#ifndef SORT_H
#define SORT_H

#include <stddef.h>

typedef int (*comparator) (const void*, const void*);

void merge_sort(void* base, size_t nmemb, size_t size, comparator compar);
void quick_sort(void* base, size_t nmemb, size_t size, comparator compar);
void heap_sort(void* base, size_t nmemb, size_t size, comparator compar);

#endif