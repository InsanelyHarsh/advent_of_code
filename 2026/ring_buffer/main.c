#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

struct ring_buffer {
    size_t elem_size;   // bytes per element
    size_t capacity;    // number of elements
    size_t head;        // next index to read
    size_t tail;        // next index to write
    size_t count;       // elements currently stored
    void* buffer;
};

struct ring_buffer* new_ring_buffer(size_t elem_size, size_t capacity) {
    if (elem_size == 0 || capacity == 0) return NULL;
    //CLAUDE
    if (capacity > SIZE_MAX / elem_size) return NULL;

    //CLAUDE: use calloc instead of malloc
    void* buffer = calloc(capacity, elem_size);
    if (buffer == NULL) return NULL;

    struct ring_buffer* rb = malloc(sizeof(struct ring_buffer));
    if (rb == NULL) {
        //CLAUDE: freeing buffer
        free(buffer);
        return NULL;
    }

    *rb = (struct ring_buffer){
        .elem_size = elem_size,
        .capacity = capacity,
        .head = 0,
        .tail = 0,
        .count = 0,
        .buffer = buffer
    };

    return rb;
}

void free_ring_buffer(struct ring_buffer* rb) {
    if (rb == NULL) return;
    free(rb->buffer);
    free(rb);
}

// Returns 0 on success, -1 if rb/val is NULL or the buffer is full.
int insert_ring_buffer(struct ring_buffer* rb, const void* val) {
    if (rb == NULL || val == NULL) return -1;
    if (rb->count == rb->capacity) return -1;

    memcpy((char*)rb->buffer + rb->tail * rb->elem_size, val, rb->elem_size);
    rb->tail = (rb->tail + 1) % rb->capacity;
    rb->count++;
    return 0;
}

// Copies the oldest element into out. Returns 0 on success, -1 if empty.
int get_ring_buffer(struct ring_buffer* rb, void* out) {
    if (rb == NULL || out == NULL) return -1;
    if (rb->count == 0) return -1;

    memcpy(out, (char*)rb->buffer + rb->head * rb->elem_size, rb->elem_size);
    rb->head = (rb->head + 1) % rb->capacity;
    rb->count--;
    return 0;
}

int main(void) {
    struct ring_buffer* rb = new_ring_buffer(sizeof(int), 3);
    if (rb == NULL) return 1;

    int out;

    printf("get on empty: %d\n", get_ring_buffer(rb, &out));

    for (int v = 10; v <= 13; v++) {
        printf("insert %d: %d\n", v, insert_ring_buffer(rb, &v));
    }

    for (int i = 0; i < 2; i++) {
        if (get_ring_buffer(rb, &out) == 0) printf("got %d\n", out);
    }
    for (int v = 20; v <= 21; v++) {
        printf("insert %d: %d\n", v, insert_ring_buffer(rb, &v));
    }

    while (get_ring_buffer(rb, &out) == 0) printf("got %d\n", out);
    printf("get on empty: %d\n", get_ring_buffer(rb, &out));

    free_ring_buffer(rb);
    return 0;
}
