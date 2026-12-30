#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "hash.h"

struct BRHash *brhash_new(size_t bucketCount) {
    struct DynArr **buckets = malloc(bucketCount * sizeof(struct DynArr*));

    for (int i=0; i<bucketCount; i++) {
        struct DynArr *bucket = dynarr_new(10);
        buckets[i] = bucket;
    }

    struct BRHash *hash = malloc(sizeof(struct BRHash*));
    hash->bucketCount = bucketCount;
    hash->buckets = buckets;

    return hash;
}

size_t brhash_bucket(struct BRHash *hash, int value) {
    size_t bucketCount = hash->bucketCount;
    size_t bucketIndex = value % bucketCount;
    return bucketIndex;
}

void brhash_add(struct BRHash *hash, int value) {
    size_t bucketIndex = brhash_bucket(hash, value);
    struct DynArr *bucket = hash->buckets[bucketIndex];
    dynarr_add(bucket, value);
}

bool brhash_contains(struct BRHash *hash, int value) {
    size_t bucketIndex = brhash_bucket(hash, value);
    struct DynArr *bucket = hash->buckets[bucketIndex];
    return dynarr_contains(bucket, value);
}

int hashMain() {
    struct BRHash *hash = brhash_new(10);
    brhash_add(hash, 1);
    brhash_add(hash, 2);

    printf("1 exists? %d\n", brhash_contains(hash, 1));
    printf("2 exists? %d\n", brhash_contains(hash, 2));
    printf("3 exists? %d\n", brhash_contains(hash, 3));

    return 0;
}
