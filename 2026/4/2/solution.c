#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>

bool tryPrefix(char *barcode, size_t len) {
    char prefix[len+1];
    strncpy(prefix, barcode, len);
    prefix[len] = '\0';

    // Don't count the null terminator
    size_t barcodeLen = strlen(barcode) - 1;
    char chunk[len+1];

    for (int i=len; i<barcodeLen; i+=len) {
        // Construct chunk
        if (i+len > barcodeLen) {
            int chunkLen = barcodeLen-i;
            strncpy(chunk, barcode+i, barcodeLen-i);
            chunk[chunkLen] = '\0';
        }
        else {
            strncpy(chunk, barcode+i, len);
            chunk[len] = '\0';
        }

        // compare chunk char by char with prefix
        for (int j=0; j<len; j++) {
            // If we've reached end of barcode as this chunk was truncated then no more chars to compare
            if (chunk[j] == '\0') {
                break;
            }

            if (prefix[j] != chunk[j]) {
                // If this char in prefix is set but this char in chunk is wildcard then treat it as a match
                if (chunk[j] == '?') {
                    continue;
                }

                // If this char in prefix is a wildcard then set it to the matching char in chunk (it'll be locked to this char for future chunks)
                if (prefix[j] == '?') {
                    prefix[j] = chunk[j];
                }
                else {
                    return false;
                }
            }
        }
    }
    return true;
}

char *readAll(FILE *fp) {
    char buff[1024];

    int allCapacity = 1024;
    size_t allPos = 0;

    char *all = malloc(allCapacity);
    if (all == NULL) {
        printf("Could not allocate all\n");
        exit(-1);
    }

    void *res = fgets(buff, sizeof(buff), fp);
    while (res != NULL) {
        // buff contains the newline just prior to the null char.  We need to drop the newline.  
        int lineLen = strlen(buff) - 1;

        if ((allPos + lineLen) > allCapacity) {
            allCapacity = allCapacity * 2;
            all = realloc(all, allCapacity);
        }

        memcpy(all+allPos, &buff, lineLen);
        allPos+=lineLen;
        res = fgets(buff, sizeof(buff), fp);
    }

    // add null terminator back in
    all[allPos] = '\0';

    return all;
}

int main() {
    FILE *fp = fopen("input.txt", "r");
    if (!fp) {
        printf("Could not open file\n");
        exit(-1);
    }

    char *all = readAll(fp);
    printf("all: %s\n", all);
    size_t barcodeLen = strlen(all);

    for (int len=1; len<=barcodeLen; len++) {
        if (tryPrefix(all, len)) {
            printf("Solution: %d\n", len);
            break;
        }
    }

    return 0;
}
