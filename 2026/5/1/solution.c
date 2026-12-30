#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "functions.h"
#include "../../lib/hash.h"

#define OPS_LEN 9

// Puzzle input
// [9] [3] [0->4] [/3] [*6] [bksp] [*9] [oct] [1->9]
// ops:
// 0: [9]
// 1: [3]
// 2: [0->4]
// 3: [/3]
// 4: [*6]
// 5: [bksp]
// 6: [*9]
// 7: [oct]
// 8: [1->9]
//
int ops[OPS_LEN] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
int totalOps = 0;
int sumResults = 0;

void doOps(long currResult, struct BRHash *hash, int depth) {
    long result = 0;
    for (int i=0; i<OPS_LEN; i++) {
        totalOps++;
        result = operate(currResult, i);

        if (! brhash_contains(hash, result)) {
            brhash_add(hash, result);
            sumResults += result;
            printf("Updated sum: %d with result: %ld\n", sumResults, result);

        }

        if (depth <= 1) {
            doOps(result, hash, depth+1);
        }
    }
}

int main() {
    struct BRHash *hash = brhash_new(1024);
    long result = 0;

    doOps(result, hash, 0);

    // Expect: 9 + 81 + (9*9*9) = 90 + 729 = 819
    printf("total ops: %d, sum of results: %d\n", totalOps, sumResults);

    return 0;
}

