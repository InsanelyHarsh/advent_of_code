
#ifndef LISTED_LIST_H
#define LISTED_LIST_H

struct linked_list {
    struct linked_list* next;
    void* val; //storing generic val in linked_list
    /*for hashmap - array of key-val will be stored, key-val can be made using vector*/
    // struct vector* val;
};

struct linked_list* new_ll();
struct linked_list* new_node(void* val);
void ll_add(struct linked_list* head, void* val);
#endif