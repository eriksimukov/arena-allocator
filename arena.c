/* Code for arena funcs */

#include <stdlib.h>
#include <stdint.h>
#include "arena.h"

int arena_init(Arena *a, size_t capacity) {
    a->base = malloc(capacity);
    if (a->base == NULL)
        return -1;
    a->capacity = capacity;
    a->offset = 0;

    return 0;
}

void *arena_alloc(Arena *a, size_t size, size_t align) {
    if (align == 0 || (align & (align - 1)) != 0)
        return NULL;

    unsigned char *current = a->base + a->offset;
    uintptr_t bitcurrent = (uintptr_t)current;
    uintptr_t aligned = (bitcurrent + (align - 1)) & ~(align - 1);
    uintptr_t padding = aligned - bitcurrent;

    if (a->capacity - a->offset < size + padding)
        return NULL;
    
    a->offset += size + padding;

    return (unsigned char *)aligned;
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
