#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define OPS_LEN 9

char *replaceChar(char *input, char from, char to) {
    int len = strlen(input);
    char *new = malloc(len+1);
    for (int i=0; i<len; i++) {
        char c = input[i];
        if (c == from) {
            new[i] = to;
        }
        else {
            new[i] = input[i];
        }
    }
    new[len] = '\0'; 

    return new;
}

long octal(long curr) {
    long result = 0;

    // Assume curr is no larger than 8^3-1 (511) for now ...
    if (curr > 511) {
        printf("octal overload\n");
        exit(-1);
    }

    long currRemaining = curr;

    // collect multiples of 8^2 (64)
    // Represented as decimal hundreds
    if (currRemaining > 63) {
        int hundredsDigit = currRemaining / 64;
        result += (100*hundredsDigit);
        currRemaining -= (100*hundredsDigit);
    }

    // collect multiples of 8^1 (8)
    // Represented as decimal tens
    if (currRemaining > 7) {
        int tensDigit = currRemaining / 8;
        result += (10*tensDigit);
        currRemaining -= (10*tensDigit);
    }

    // collect multiples of 8^0 (1)
    // Represented as decimal units
    if (currRemaining > 0) {
        int unitsDigit = currRemaining / 1;
        result += unitsDigit;
        currRemaining -= unitsDigit;
    }

    return result;
}

long operate(long curr, int op) {
    char strCurr[255];
    switch(op) {
        case 0: // [9]
            return (curr*10) + 9;
        case 1: // [3]
            return (curr*10) + 3;
        case 2: // [0->4]
            sprintf(strCurr, "%ld", curr);
            char *replaced = replaceChar(strCurr, '0', '4');
            return strtol(replaced, NULL, 10);
        case 3: // [/3]
            return curr/3;
        case 4: // [*6]
            return curr*6;
        case 5: // [bksp]
            return curr/10;
        case 6: // [*9]
            return curr*9;
        case 7: // [oct]
            return octal(curr);
        default:
            printf("unhandled op %d\n", op);
            return -1;
    }
}


// Puzzle input
// [9] [3] [0->4] [/3] [*6] [bksp] [*9] [oct] [1->9]
int main() {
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
    
    int ops[OPS_LEN] = {0, 1, 2, 3, 4, 5, 6, 7, 8};

    int totalOps = 0;

    // Triply nested loop to get each combo up to 3 ops in length
    for (int i=0; i<OPS_LEN; i++) {
        // Do the single operation from start of 0
        long singleResult = operate(0, i);
        printf("Considering single op %d - result: %ld\n", i, singleResult);
        totalOps++;
        for (int j=0; j<OPS_LEN; j++) {
            printf("Considering ops %d and %d\n", i, j);
            totalOps++;
            for (int k=0; k<OPS_LEN; k++) {
                printf("Considering ops %d, %d and %d\n", i, j, k);
                totalOps++;
            }
        }
    }

    // Expect: 9 + 81 + (9*9*9) = 90 + 729 = 819
    printf("total ops: %d\n", totalOps);


    return 0;
}

