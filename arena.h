#ifndef ARENA_H
#define ARENA_H

#include <stddef.h>

typedef struct {
    unsigned char *base;            // start of the big block
    size_t capacity;                // total size of the block in bytes
    size_t offset;                  // how many bytes are already handed out
} Arena;

int   arena_init(Arena *a, size_t capacity);
void *arena_alloc(Arena *a, size_t size, size_t align);
void  arena_reset(Arena *a);
void  arena_destroy(Arena *a);

#endif
