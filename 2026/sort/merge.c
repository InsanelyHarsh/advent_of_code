#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef int (*comparator) (const void*, const void*);

void sort(void* arr, size_t size, comparator compar, int l, int m, int r) {

    void* temp = malloc(size*(r-l+1));
    if (temp == NULL) return;
    int k = 0; //temp idx

    int i = 0; //0..m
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
    memcpy(arr, temp, size*k);
}

void merge(void* arr, size_t size, comparator compar, int l, int r) {
    if (l >= r) return;

    int m = (r+l)/2;

    merge(arr, size, compar, l, m);
    merge(arr, size, compar, m+1, r);

    // sort
    sort(arr, size, compar, l, m, r);
}

void msort(void* base, size_t nmemb, size_t size, comparator compar) {
    merge(base, size, compar, 0, nmemb-1);
}

int int_com(const void* a, const void* b) {
    if (*(int*)a == *(int*)b) {
        return 0;
    }

    if (*(int*)a < *(int*)b) return -1;

    return 1;
}

int main() {
    int arr[6] = {3, 1, 5, 10, 2, 4};

    msort(arr, 6, sizeof(int), &int_com);

    for(int i=0;i<6;i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}