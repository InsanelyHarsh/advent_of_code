#include "map.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASHMAP_SIZE 10

// storing key,val pair 
// key & val will be void - ask for size & comparator to compare key

struct hash_map new_map(size_t key_size, size_t val_size, int (*comparator) (const void* a, const void* b)) {
    return (struct hash_map) {
        .bucket_len = HASHMAP_SIZE,
        // each bucket is an embedded head node (not a pointer), so size by the struct.
        // calloc zeroes them: head->next = NULL, head->val = NULL.
        .bucket = calloc(HASHMAP_SIZE, sizeof(struct linked_list)),
    };
}

// cast to unsigned so negative keys don't produce a negative index
static size_t bucket_index(const struct hash_map* map, const void* key) {
    return (unsigned int)*(const int*)key % map->bucket_len;
}

// TODO: currently implemented for int
// node->val points to a malloc'd int[2]: {key, value}
void* get(struct hash_map* map, const void* key) {
    if (map == NULL || map->bucket == NULL) return NULL;

    struct linked_list* head = &map->bucket[bucket_index(map, key)];

    // head is a sentinel; entries start at head->next
    for (struct linked_list* node = head->next; node != NULL; node = node->next) {
        int* arr = node->val;
        if (arr[0] == *(const int*)key) {
            return arr + 1;
        }
    }

    return NULL;
}

void store(struct hash_map* map, const void* key, const void* val) {
    if (map == NULL || map->bucket == NULL) return;

    struct linked_list* prev = &map->bucket[bucket_index(map, key)];

    // walk the whole chain: update in place if key exists, else stop at the tail
    for (struct linked_list* node = prev->next; node != NULL; node = node->next) {
        int* arr = node->val;
        if (arr[0] == *(const int*)key) {
            arr[1] = *(const int*)val;
            return; // updated, don't append a duplicate
        }
        prev = node;
    }

    // key not found: append a new node at the tail (chain is preserved)
    int* arr = malloc(sizeof(int) * 2);
    if (arr == NULL) return;
    arr[0] = *(const int*)key;
    arr[1] = *(const int*)val;

    prev->next = new_node(arr);
    if (prev->next == NULL) free(arr);
}
