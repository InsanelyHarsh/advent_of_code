// #include <stdio.h>
#include "heap.h"
#include <string.h>


#define BUFFER_SIZE 100;


int str_to_int(char* str) {
    // printf("str_to_int %s\n", str);
    int idx = 0;
    int res = 0;
    while(1) {
        // printf("str_to_int char:%d\n", str[idx]);
        if (str[idx] == '\0' || str[idx] == '\n') break;
        res = str[idx]-'0' + res*10;
        idx++;
    }
    // printf("str_to_int result:%d\n\n", res);

    return res;
}

int compare_int(const void* a, const void* b) {
    // printf("comparing %d %d\n\n", *(int*)a, *(int*)b);
    if (*(int*)a > *(int*)b) return 1;
    if (*(int*)a < *(int*)b) return -1;
    return 0;
}


struct h_bucket {
    int idx;
    int occurance;
};
int compare_occur(const void* a, const void* b) {
    // printf("comparing %d %d\n\n", *(int*)a, *(int*)b);
    struct h_bucket* _a = (struct h_bucket*)a;
    struct h_bucket* _b = (struct h_bucket*)b;
    if (_a->occurance > _b->occurance) return 1;
    if (_a->occurance < _b->occurance) return -1;

    if (_a->idx > _b->idx) return 1;
    if (_a->idx < _b->idx) return -1;

    return 0;
}

int main(int argc, char** argv) {
    // read input
    if (argc != 2) {
        fprintf(stderr, "invalid input");
        return 1;
    }

    // int fd = open(argv[1], "r");
    // if (fd == -1) {
    //     return 1;
    // }

    FILE *fd = fopen(argv[1], "r");
    if (fd == NULL){
        printf("Unable to open file.");
        return 1;
    }

    // int bucket[1000] = {0};
    char line[256];

    struct h_bucket h_bucket_arr[1000];
    memset(h_bucket_arr, 0, sizeof(struct h_bucket)*1000); 

    printf("populating bucket\n");

    while (fgets(line, sizeof(line), fd)) {
        // bucket[str_to_int(line)] += 1;
        int idx = str_to_int(line);
        h_bucket_arr[idx].idx = idx;
        h_bucket_arr[idx].occurance++;
    }
    fclose(fd);

    printf("bucket populated, heapifying\n");

    printf("bucket: ");

    for(int i=0;i<1000;i++) {
        printf("%d ", h_bucket_arr[i].idx);
    }
    printf("\n");


    // itr through bucket
    build_max_heap(h_bucket_arr, sizeof(struct h_bucket), 1000, &compare_occur);

    printf("\n\nbucket(heaped): ");

    for(int i=0;i<1000;i++) {
        printf("(%d %d)", h_bucket_arr[i].idx, h_bucket_arr[i].occurance);
    }

    printf("\n");

    // (421 7)(766 5)(832 6)
    // 421*766*832

    return 0;
}

