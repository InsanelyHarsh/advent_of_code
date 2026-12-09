// #include <stdio.h>
#include "heap.h"
#include <string.h>


#define BUFFER_SIZE 100
#define MAX_ID 1000


int str_to_int(char* str) {
    // printf("str_to_int %s\n", str);
    int idx = 0;
    int res = 0;
    while(1) {
        // printf("str_to_int char:%d\n", str[idx]);
        // NOTE: claude assisted
        if (str[idx] < '0' || str[idx] > '9') break;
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
        fprintf(stderr, "invalid input\n");
        return 1;
    }

    // int fd = open(argv[1], "r");
    // if (fd == -1) {
    //     return 1;
    // }

    FILE *fd = fopen(argv[1], "r");
    if (fd == NULL){
        printf("Unable to open file.\n");
        return 1;
    }

    // int bucket[1000] = {0};
    char line[256];

    struct h_bucket h_bucket_arr[MAX_ID];
    memset(h_bucket_arr, 0, sizeof(h_bucket_arr));

    while (fgets(line, sizeof(line), fd)) {
        // bucket[str_to_int(line)] += 1;
        if (line[0] < '0' || line[0] > '9') continue;  // skip blank/invalid lines
        int idx = str_to_int(line);
        if (idx < 0 || idx >= MAX_ID) {
            fprintf(stderr, "ID out of range: %d\n", idx);
            return 1;
        }
        h_bucket_arr[idx].idx = idx;
        h_bucket_arr[idx].occurance++;
    }
    fclose(fd);

    build_max_heap(h_bucket_arr, sizeof(struct h_bucket), MAX_ID, &compare_occur);

    // a heap only guarantees arr[0] is the max; arr[1], arr[2] are NOT the 2nd/3rd largest.
    // pop the max three times; each popped element lands at the end of the array.
    size_t n = MAX_ID;
    long long product = 1;
    for (int k = 0; k < 3; k++) {
        heap_pop(h_bucket_arr, sizeof(struct h_bucket), &n, &compare_occur);
        printf("#%d: id=%d count=%d\n", k + 1, h_bucket_arr[n].idx, h_bucket_arr[n].occurance);
        product *= h_bucket_arr[n].idx;
    }

    printf("%lld\n", product);

    return 0;
}

