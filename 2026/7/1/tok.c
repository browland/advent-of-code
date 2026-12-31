#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tok.h"

StringView token(char *string, const size_t tokenIx, char *delimiter) {
    size_t prevDelimIx = -1;
    char *delimPtr = strstr(string, delimiter);
    if (delimPtr == NULL) {
        return (StringView) {
            .offsetPtr = NULL,
            .len = 0
        };
    }
    size_t currDelimIx = delimPtr - string; 
    size_t lenToken = currDelimIx - prevDelimIx - 1;

    size_t thisTokenIx = 0;
    while (lenToken == 0 || thisTokenIx < tokenIx) {
        prevDelimIx = currDelimIx;
        char *delimPtr = strstr(string+prevDelimIx+1, delimiter);
        if (delimPtr == NULL) {
            currDelimIx = strlen(string);
            if (currDelimIx - prevDelimIx == 1) {
                return (StringView) {
                    .offsetPtr = NULL,
                    .len = 0
                };
            }
            else {
                lenToken = currDelimIx - prevDelimIx - 1;
                break;
            }
            break;
        }

        currDelimIx = delimPtr - string;
        lenToken = currDelimIx - prevDelimIx - 1;

        thisTokenIx++;
    }

    // at this point the token is between prev and curr delim index and we have its length

    return (StringView) {
        .offsetPtr = string + prevDelimIx + 1,
        .len = lenToken
    };

}

void toCStr(char *buff, StringView stringView) {
    memcpy(buff, stringView.offsetPtr, stringView.len);
    buff[stringView.len] = '\0';
}

