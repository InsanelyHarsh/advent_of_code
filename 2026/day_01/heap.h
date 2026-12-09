#include <stdio.h>

#ifndef HEAP_H
#define HEAP_H

void build_max_heap(void* arr, size_t size, size_t n, int (*compare)(const void *, const void *));

#endif