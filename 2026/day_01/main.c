#include <stdio.h>
#include "../heap/heap.h"
#include <string.h>


#define BUFFER_SIZE 100
#define MAX_ID 1000

int str_to_int(char* str) {
    int idx = 0;
    int res = 0;
    while(1) {
        // NOTE: claude assisted
        if (str[idx] < '0' || str[idx] > '9') break;
        res = str[idx]-'0' + res*10;
        idx++;
    }
    return res;
}

struct h_bucket {
    int idx;
    int occurance;
};

int compare_occur(const void* a, const void* b) {
    struct h_bucket* _a = (struct h_bucket*)a;
    struct h_bucket* _b = (struct h_bucket*)b;
    if (_a->occurance > _b->occurance) return -1;
    if (_a->occurance < _b->occurance) return 1;

    return 0;
}


int main(int argc, char** argv) {
    if (argc != 2) {
        fprintf(stdout, "usage: cmd <file_name>\n");
        return 1;
    }

    FILE *fd = fopen(argv[1], "r");
    if (fd == NULL){
        printf("Unable to open file.\n");
        return 1;
    }

    char line[256];
    struct h_bucket h_bucket_arr[MAX_ID];

    memset(h_bucket_arr, 0, sizeof(h_bucket_arr));

    while (fgets(line, sizeof(line), fd)) {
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

    build_heap(h_bucket_arr, sizeof(struct h_bucket), MAX_ID, &compare_occur);

    size_t n = MAX_ID;
    long long product = 1;
    int k = 0;
    while(1) {
        if (k == 3) break;

        heap_pop(h_bucket_arr, sizeof(struct h_bucket), &n, &compare_occur);
        if (h_bucket_arr[n].occurance == 0) {
            continue;
        }

        printf("#%d: id=%d count=%d\n", k + 1, h_bucket_arr[n].idx, h_bucket_arr[n].occurance);
        product *= h_bucket_arr[n].idx;
        k++;
    }

    printf("%lld\n", product);
}
