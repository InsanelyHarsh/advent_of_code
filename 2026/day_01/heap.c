#include <stdio.h>
#include <string.h>
#include "heap.h"

// heapify, heap sort, add, min/max

void swap(void* a, void* b, size_t size) {
    char temp[size];

    memcpy(temp, a, size);
    memcpy(a, b, size);
    memcpy(b, temp, size);
}

struct Heap {
    void *arr;
    size_t size;
    size_t n;
    int (*compare)(const void *, const void *);
};

// maintains max-heap property
void heapify(struct Heap* heap, size_t idx) {
    int left = idx*2+1; 
    int right = idx*2+2;

    int largest = idx;
    if (left < heap-> n && heap->compare(heap->arr+largest*heap->size, heap->arr+left*heap->size) < 0) {
        largest = left;
    }

    if (right < heap-> n && heap->compare(heap->arr+largest*heap->size, heap->arr+right*heap->size) < 0) {
        largest = right;
    }

    if (largest == idx) return;

    // printf("updating heap->arr (%ld %d %d) %d\n", idx, left, right, largest);

    swap((char*)heap->arr + largest * heap->size, (char*)heap->arr + idx * heap->size, heap->size);
    // char *temp = ((char*)arr + largest*size);

    // memccpy((char*)arr+largest*size, (char*)arr+idx*size, 0, size);
    // memccpy((char*)arr+idx*size, (char*)arr+largest*size, 0, size);

    // *((char*)arr + largest*size) = *((char*)arr + idx*size);
    // *((char*)arr + idx*size) = *temp;

    heapify(heap, largest);
}

// wrapper function that calls max-heapify
void build_max_heap(void* arr, size_t size, size_t n, int (*compare)(const void *, const void *)) {
    struct Heap heap = {
        .arr = arr,
        .size = size,
        .n = n,
        .compare = compare
    };

    for (size_t i = n / 2; i-- > 0;) {
        heapify(&heap, i);
    }
}

// NOTE: claude assisted
void heap_pop(void* arr, size_t size, size_t* n, int (*compare)(const void *, const void *)) {
    if (*n == 0) return;

    swap(arr, (char*)arr + (*n - 1) * size, size);
    (*n)--;

    struct Heap heap = {
        .arr = arr,
        .size = size,
        .n = *n,
        .compare = compare
    };
    heapify(&heap, 0);
}