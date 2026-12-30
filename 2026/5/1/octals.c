#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "functions.h"

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage ./a.out <decimal>\n");
        return -1;
    }

    long val = strtol(argv[1], NULL, 10);

    printf("Octal of %ld is %ld\n", val, octal(val));

    return 0;
}

