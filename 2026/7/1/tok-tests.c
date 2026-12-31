#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tok.h"

void test(StringView sv, char *expected) {
    if (sv.len == 0 && sv.offsetPtr == NULL) {
       if (expected == NULL) {
        printf("PASS\n");
        return;
       }
       else {
        printf("FAIL: expected %s but StringView empty\n", expected);
        return;
       }
    }

    char buff[sv.len+1];
    toCStr(buff, sv);
    if (strcmp(expected, buff) == 0) {
        printf("PASS\n");
    }
    else {
        printf("FAIL: expected %s but token was: [%s]\n", expected, buff);
    }
}

int main() {
    StringView sv;

    sv = token("hello cruel world", 0, " ");
    test(sv, "hello");

    sv = token(" hello cruel world", 0, " ");
    test(sv, "hello");

    sv = token("hello cruel world", 1, " ");
    test(sv, "cruel");

    sv = token("hello cruel world", 2, " ");
    test(sv, "world");

    sv = token("hello cruel world ", 2, " ");
    test(sv, "world");

    sv = token("+387,+7", 0, ",");
    test(sv, "+387");

    sv = token("+387,+7", 1, ",");
    test(sv, "+7");

    sv = token("", 0, " ");
    test(sv, NULL);

    return 0;
}
