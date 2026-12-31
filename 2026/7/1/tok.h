#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *offsetPtr;
    size_t len;
} StringView;

StringView token(char *string, const size_t tokenIx, char *delimiter);

void toCStr(char *buff, StringView stringView);

