#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "dynarr.h"

// This is all hardcoded for (4 byte) ints for now.

struct DynArr *dynarr_new(size_t capacity) {
    void *values = malloc(capacity * sizeof(int));

    struct DynArr *dynArr = malloc(sizeof(struct DynArr));
    dynArr->size = 0;
    dynArr->capacity = capacity;
    dynArr->values = values;

    return dynArr;
}

void dynarr_add(struct DynArr *dynArr, int value) {
    if (dynArr->size == dynArr->capacity) {
        size_t newCapacity = dynArr->capacity*2;
        dynArr->values = realloc(dynArr->values, sizeof(int) * newCapacity);
        dynArr->capacity = newCapacity;
    }

    size_t offset = dynArr->size;
    dynArr->values[offset] = value;
    dynArr->size++;
}

int dynarr_get(struct DynArr *dynArr, size_t offset) {
    return dynArr->values[offset];
}

bool dynarr_contains(struct DynArr *dynArr, int value) {
    for (size_t i=0; i<dynArr->size; i++) {
        if (dynArr->values[i] == value) {
            return true;
        }
    }

    return false;
}

int main_() {
    struct DynArr *dynArr = dynarr_new(1);
    dynarr_add(dynArr, 1);
    dynarr_add(dynArr, 2);
    dynarr_add(dynArr, 3);
    dynarr_add(dynArr, 4);

    printf("offset 2: %d\n", dynarr_get(dynArr, 2));

    return 0;
}
