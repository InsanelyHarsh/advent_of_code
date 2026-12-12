#include "sort.h"
#include <stddef.h>

//TODO: claude
static void swap_bytes(void* a, void* b, size_t size) {
    unsigned char* x = a;
    unsigned char* y = b;
    for (size_t i = 0; i < size; i++) {
        unsigned char t = x[i];
        x[i] = y[i];
        y[i] = t;
    }
}

// sift element at idx down so the subtree rooted at idx is a heap
// is_max = 1 -> max-heap, 0 -> min-heap
static void heapify(char* arr, size_t n, size_t size, size_t idx, comparator compar, int is_max) {
    for (;;) {
        size_t p = idx;
        size_t left = idx*2 + 1;
        size_t right = idx*2 + 2;

        if (left < n) {
            // compare left with parent
            int c = compar(arr+size*p, arr+size*left);
            if ((is_max && c<0) || (!is_max && c>0)) {
                p = left;
            }
        }

        if (right < n) {
            // compare right with current winner
            int c = compar(arr+size*p, arr+size*right);
            if ((is_max && c<0) || (!is_max && c>0)) {
                p = right;
            }
        }

        if (p == idx) return;

        swap_bytes(arr+size*idx, arr+size*p, size);
        idx = p; // continue sifting down from the child
    }
}

// remove top element: swap with last element, heapify 0..n-2.
// the popped element ends up at index n-1
static void heap_pop(char* arr, size_t n, size_t size, comparator compar, int is_max) {
    if (n < 2) return;
    swap_bytes(arr, arr+size*(n-1), size);
    heapify(arr, n-1, size, 0, compar, is_max);
}

void heap_sort(void* base, size_t nmemb, size_t size, comparator compar) {
    if (nmemb < 2) return;
    char* arr = base;

    // build max-heap bottom-up: O(n)
    for (size_t i = nmemb/2; i-- > 0;) {
        heapify(arr, nmemb, size, i, compar, 1);
    }

    // repeatedly move the max to the end -> ascending order
    for (size_t n = nmemb; n > 1; n--) {
        heap_pop(arr, n, size, compar, 1);
    }
}
