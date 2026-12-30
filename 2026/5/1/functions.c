#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>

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

    long currRemaining = curr;

    int power = 0;
    while (currRemaining > 0) {
        long factor = pow(8, power);
        long multiples = currRemaining / factor;
        long residue = multiples % 8;
        long powerOfTen = pow(10, power);
        result += powerOfTen * residue;
        currRemaining -= (factor * residue);
            
        power++;
    }

    return result;
}

long operate(long curr, int op) {
    char strCurr[255];
    char *replaced;
    switch(op) {
        case 0: // [9]
            return (curr*10) + 9;
        case 1: // [3]
            return (curr*10) + 3;
        case 2: // [0->4]
            sprintf(strCurr, "%ld", curr);
            replaced = replaceChar(strCurr, '0', '4');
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
        case 8: // [1->9]
            sprintf(strCurr, "%ld", curr);
            replaced = replaceChar(strCurr, '1', '9');
            return strtol(replaced, NULL, 10);
        default:
            printf("unhandled op %d\n", op);
            return -1;
    }
}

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
char *printOp(int op) {
    switch(op) {
        case 0: // [9]
            return "[9]";
        case 1: // [3]
            return "[3]";
        case 2: // [0->4]
            return "[0-4]";
        case 3: // [/3]
            return "[/3]";
        case 4: // [*6]
            return "[*6]";
        case 5: // [bksp]
            return "[bksp]";
        case 6: // [*9]
            return "[*9]";
        case 7: // [oct]
            return "[oct]";
        case 8: // [1->9]
            return "[1-9]";
        default:
            printf("unhandled op %d\n", op);
            exit(-1);
    }
}

bool checkOverflow(long val) {
    // Can't represent more than 4 digits
    return val <= 9999;
}


