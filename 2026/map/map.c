#include "map.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASHMAP_SIZE 10

// Each entry is stored as one malloc'd blob: [key bytes][padding][val bytes].
// The value starts at val_offset (key_size rounded up to max_align_t) so the
// pointer returned by get() is safely aligned for any value type.
// Keys are hashed and copied by raw bytes, so they must be plain value types
// (ints, structs without padding, etc.) — not pointers to data like char* strings.

struct hash_map new_map(size_t key_size, size_t val_size, int (*comparator) (const void* a, const void* b)) {
    return (struct hash_map) {
        .bucket_len = HASHMAP_SIZE,
        // each bucket is an embedded head node (not a pointer), so size by the struct.
        // calloc zeroes them: head->next = NULL, head->val = NULL.
        .bucket = calloc(HASHMAP_SIZE, sizeof(struct linked_list)),
        .key_comparator = comparator,
        .key_size = key_size,
        .val_size = val_size,
        .val_offset = (key_size + _Alignof(max_align_t) - 1) / _Alignof(max_align_t) * _Alignof(max_align_t),
    };
}

// FNV-1a over the key's bytes
static size_t bucket_index(const struct hash_map* map, const void* key) {
    const unsigned char* p = key;
    size_t h = 14695981039346656037u;
    for (size_t i = 0; i < map->key_size; i++) {
        h ^= p[i];
        h *= 1099511628211u;
    }
    return h % map->bucket_len;
}

// returns a pointer to the stored value (inside the map), or NULL if key is absent
void* get(struct hash_map* map, const void* key) {
    if (map == NULL || map->bucket == NULL) return NULL;

    size_t hash_idx = bucket_index(map, key);
    struct linked_list* head = &map->bucket[hash_idx];
    // printf("hash: %ld\n", hash_idx);

    // head is a sentinel; entries start at head->next
    for (struct linked_list* node = head->next; node != NULL; node = node->next) {
        // key sits at the start of the blob, so node->val can be compared directly
        if (map->key_comparator(node->val, key) == 0) {
            return (char*)node->val + map->val_offset;
        }
    }

    // printf("not found\n");
    return NULL;
}

void store(struct hash_map* map, const void* key, const void* val) {
    if (map == NULL || map->bucket == NULL) return;

    struct linked_list* prev = &map->bucket[bucket_index(map, key)];

    // walk the whole chain: update in place if key exists, else stop at the tail
    for (struct linked_list* node = prev->next; node != NULL; node = node->next) {
        if (map->key_comparator(node->val, key) == 0) {
            memcpy((char*)node->val + map->val_offset, val, map->val_size);
            return;
        }
        prev = node;
    }

    void* kv = malloc(map->val_offset + map->val_size);
    if (kv == NULL) return;
    memcpy(kv, key, map->key_size);
    memcpy((char*)kv + map->val_offset, val, map->val_size);

    prev->next = new_node(kv);
    if (prev->next == NULL) free(kv);
}

void free_map(struct hash_map* map) {
    if (map == NULL || map->bucket == NULL) return;

    for (size_t i = 0; i < map->bucket_len; i++) {
        struct linked_list* node = map->bucket[i].next;
        while (node != NULL) {
            struct linked_list* next = node->next;
            free(node->val);
            free(node);
            node = next;
        }
    }
    free(map->bucket);
    map->bucket = NULL;
}
