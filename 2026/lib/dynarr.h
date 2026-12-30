#include <stdlib.h>
#include <stdbool.h>

// This is all hardcoded for (4 byte) ints for now.

struct DynArr {
    // TODO hardcoded to int
    int *values;
    size_t size;
    size_t capacity;
};

struct DynArr *dynarr_new(size_t capacity);

void dynarr_add(struct DynArr *dynArr, int value);

int dynarr_get(struct DynArr *dynArr, size_t offset);

bool dynarr_contains(struct DynArr *dynArr, int value);
