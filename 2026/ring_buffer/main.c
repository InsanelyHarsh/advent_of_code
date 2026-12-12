#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct ring_buffer {
    size_t size;
    size_t buf_size;
    int head;
    int tail;
    void* buffer;
};

struct ring_buffer* new_ring_buffer(size_t size, size_t buf_size) {

    void* buffer = malloc(size*buf_size);
    if (buffer == NULL) return NULL;

    // struct ring_buffer rb = {
    //     .size = size,
    //     .buf_size = buf_size,
    //     .head = -1,
    //     .tail = -1,
    //     .buffer = buffer
    // };

    struct ring_buffer* rb = malloc(sizeof(struct ring_buffer));
    if (rb == NULL) return NULL;

    *rb = (struct ring_buffer){
        .size = size,
        .buf_size = buf_size,
        .head = -1,
        .tail = -1,
        .buffer = buffer
    };

    return rb;
}

void insert_ring_buffer(struct ring_buffer* rb, void* val) {
    if (rb == NULL) return;

    if (rb->head == -1) {
        rb->tail++;
    }

    (++rb->head)%rb->buf_size;
    memcpy(rb->buffer+rb->head, val, rb->size);
}

void* get_ring_buffer(struct ring_buffer* rb) {
    if (rb == NULL) return NULL; 
    if (rb->tail == -1) return NULL;

    void* res = rb->buffer+(rb->tail); 
    rb->tail++;

    return res;
}


// int main() {
//     struct ring_buffer* rb = new_ring_buffer(sizeof(int), 3);

//     int val = 10;
//     insert_ring_buffer(rb, &val);

//     int* k = get_ring_buffer(rb);
//     if (k != NULL) {
//     printf("%d\n", *k);
//     }

//     val++;
//     insert_ring_buffer(rb, &val);
//     k = get_ring_buffer(rb);
//     if (k != NULL) {
//     printf("%d\n", *k);
//     }

//     val++;
//     insert_ring_buffer(rb, &val);
//     k = get_ring_buffer(rb);
//     if (k != NULL) {
//     printf("%d\n", *k);
//     }

//     val++;
//     insert_ring_buffer(rb, &val);
//     k = get_ring_buffer(rb);
//     if (k != NULL) {
//     printf("%d\n", *k);
//     }



//     return 0;
// }