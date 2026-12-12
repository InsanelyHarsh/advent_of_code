#include <stdlib.h>
#include <string.h>
#include "sort.h"

void sort(void* arr, size_t size, comparator compar, int l, int m, int r) {

    void* temp = malloc(size*(r-l+1));
    if (temp == NULL) return;
    int k = 0; //temp idx

    int i = l; //l..m
    int j = m+1; //m..r
    while(i<=m && j<=r) {
        int c = compar((char*)arr+size*i, (char*)arr+size*j);

        if (c == 0) {// insert twice
            memcpy((char*)temp+size*k, (char*)arr+size*i, size); 
            k++;
            memcpy((char*)temp+size*k, (char*)arr+size*i, size); 
            k++;

            i++, j++;
        }else if (c < 0) {
            memcpy((char*)temp+size*k, (char*)arr+size*i, size); 
            k++;
            i++;
        }else {
            memcpy((char*)temp+size*k, (char*)arr+size*j, size); 
            k++;
            j++;
        }

    }

    // put remaining
    while(i<=m) {
        memcpy((char*)temp+size*k, (char*)arr+size*i, size); 
        k++;
        i++;
    }

    // put remaining
    while(j<=r) {
        memcpy((char*)temp+size*k, (char*)arr+size*j, size); 
        k++;
        j++;
    }

    // copy temp to arr
    memcpy((char*)arr+size*l, temp, size*k);
    free(temp);
}

void merge(void* arr, size_t size, comparator compar, int l, int r) {
    if (l >= r) return;

    int m =  l + (r-l)/2;

    merge(arr, size, compar, l, m);
    merge(arr, size, compar, m+1, r);

    // sort
    sort(arr, size, compar, l, m, r);
}

void merge_sort(void* base, size_t nmemb, size_t size, comparator compar) {
    if (base == NULL || nmemb == 0 || size == 0) return;

    merge(base, size, compar, 0, nmemb-1);
}
