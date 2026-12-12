#include "sort.h"
#include <stdio.h>

int int_compar(const void* a, const void* b) {
    if (*(int*)a == *(int*)b) {
        return 0;
    }

    if (*(int*)a < *(int*)b) return -1;

    return 1;
}

int main() {
    int arr[6] = {3, 1, 5, 10, 2, 4};

    merge_sort(arr, 6, sizeof(int), &int_compar);

    for(int i=0;i<6;i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}