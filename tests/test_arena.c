#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include "arena.h"

static void test_init(void) {
    Arena a;
    assert(arena_init(&a, 64) == 0);
    assert(a.base != NULL);
    assert(a.capacity == 64);
    assert(a.offset == 0);
    arena_destroy(&a);
}

static void test_alloc_basic(void) {
    Arena a;
    arena_init(&a, 64)
    assert(arena_alloc(a, 64, 1));
}

static void test_bad_align(void) {
    Arena c;
}

static void test_reset(void) {
    Arena a;
    arena_init(&a, 64);

    arena_alloc(&a, 10, 1);
    arena_alloc(&a, 20, 1);

    arena_reset(&a);

    assert(a.offset == 0);

    void *p = arena_alloc(&a, 8, 8);
    assert(p == a.base);

    arena_destroy(&a);
}

int main(void) {
    test_init();
    // test_alloc_basic();
    // test_alignment();
    // test_bad_align();
    // test_exact_fit();
    // test_out_of_space();
    // test_huge_size();
    test_reset();
    printf("All tests passed.\n");
    
    return 0;
}
