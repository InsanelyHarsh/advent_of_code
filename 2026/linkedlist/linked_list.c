#include "linked_list.h"
#include <stdlib.h>
#include <stdio.h>

// ask of val size
struct linked_list* new_ll() {
    // struct linked_list* ll = (struct linked_list*)malloc(sizeof(struct linked_list));
    struct linked_list* ll = malloc(sizeof(*ll));
    if (ll == NULL) return NULL;
    ll->next = NULL;
    ll->val = NULL;
    return ll;
}

// list stores the caller's pointer as-is (no copy), so val is non-const:
// the field is a writable void*, and taking const here would silently drop that promise.
struct linked_list* new_node(void* val) {
    struct linked_list* ll = malloc(sizeof(*ll));
    if (ll == NULL) return NULL;
    ll->next = NULL;
    ll->val = val;
    return ll;
}

void ll_add(struct linked_list* head, void* val) {
    struct linked_list* last = head;
    while(last->next != NULL) {
        last = last->next;
    }

    last->next = new_node(val);
}


// void ll_remove()
