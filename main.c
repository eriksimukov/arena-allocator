#include <stdio.h>
#include <string.h>
#include "arena.h"

int main(void) {
    int init_return = 0, count = 0;
    Arena a;

    init_return = arena_init(&a, 64);
    if (init_return == -1) {
        printf("Error: arena_init returns -1");
        return 1;
    }
    printf("arena_init returned %d\n", init_return);

    int *x = arena_alloc(&a, sizeof(int), _Alignof(int));
    printf("%p\n", (void *)x);
    *x = 67;
    printf("%d\n", *x);

    char *str = arena_alloc(&a, sizeof(char) * 10, _Alignof(char));
    printf("%p\n", (void *)str);
    strcpy(str, "testarray");
    printf("%s\n", str);

    double *test = arena_alloc(&a, sizeof(double), _Alignof(double));
    printf("%p\n", (void *)test);
    *test = 6.7;
    printf("%f\n", *test);

    while (arena_alloc(&a, 8, 8) != NULL)
        count++;

    printf("could allocate %d times before alloc returned NULL.\n", count);

    arena_reset(&a);

    int *y = arena_alloc(&a, sizeof(int), _Alignof(int));
    printf("%p\n", (void *)y);

    arena_destroy(&a);

    return 0;
}
