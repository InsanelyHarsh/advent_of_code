#ifndef MAP_H
#define MAP_H

#include <stddef.h>
#include "../linkedlist/linked_list.h"

// hashmap will have hash func would determine location -> having ll at the location
// usage pov
struct hash_map {
    struct linked_list *bucket;
    int (*key_comparator) (const void* a, const void* b);
    size_t bucket_len; //length of hash bucket
    size_t key_size;
    size_t val_size;
    size_t val_offset; // where the value starts inside each stored entry
};

struct hash_map new_map(size_t key_size, size_t val_size, int (*comparator) (const void* a, const void* b));
void* get(struct hash_map* map, const void* key);
void store(struct hash_map* map, const void* key, const void* val);
void free_map(struct hash_map* map);

#endif
