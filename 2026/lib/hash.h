#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "dynarr.h"

struct BRHash {
    size_t bucketCount;
    struct DynArr **buckets;
};

struct BRHash *brhash_new(size_t bucketCount);

size_t brhash_bucket(struct BRHash *hash, int value);

void brhash_add(struct BRHash *hash, int value);

bool brhash_contains(struct BRHash *hash, int value);
