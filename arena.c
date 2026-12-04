/* Code for arena funcs */

#include <stdlib.h>
#include "arena.h"

int arena_init(Arena *a, size_t capacity) {
    a->base = malloc(capacity);
    if (a->base == NULL)
        return -1;
    a->capacity = capacity;
    a->offset = 0;

    return 0;
}

void *arena_alloc(Arena *a, size_t size) {
    unsigned char *p;

    if (a->capacity - a->offset < size)
        return NULL;
    
    p = a->base + a->offset;
    a->offset += size;

    return p;
}

void arena_reset(Arena *a) {
    a->offset = 0;
}

void arena_destroy(Arena *a) {
    free(a->base);
    a->base = NULL;
    a->capacity = 0;
    a->offset = 0;
}
