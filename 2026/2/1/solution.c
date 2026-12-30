#include <stdio.h>
#include <stdlib.h>
#include <string.h>

size_t aindex(char c) {
    switch (c) {
        case 'r':
            return 0;
        case 'o':
            return 1;
        case 'y':
            return 2;
        case 'g':
            return 3;
        case 'b':
            return 4;
        case 'v':
            return 5;
        default:
            return -1;
    }
}

void inspect(char *route) {
    char prev = 'r';
    char curr;
    size_t dist = 0;

    for (int i=0; i<strlen(route); i++) {
        curr = route[i];

        if (prev != '\0') {
            if (prev == curr) {
                printf("inc by 6\n");
                dist += 6;
            }
            else {
                size_t startIndex = aindex(prev);
                size_t endIndex = aindex(curr);

                if (startIndex == -1 || endIndex == -1) {
                    printf("unexpected char %c\n", curr);
                }

                int diff = endIndex - startIndex;
                if (diff > 0) {
                    printf("inc by diff %d, curr:%c, prev:%c\n", diff, curr, prev);
                    dist += diff;
                }
                else {
                    printf("inc by negative diff\n");
                    dist += (6 + diff);
                }

            }
        }

        prev = curr;
    }


    printf("Line: %s\n", route);
    printf("Dist: %zu\n", dist);
}

int main() {

    FILE *fp = fopen("input.txt", "r");
    if (!fp) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    char line[1500];

    // Expect one line only
    char *readLine = fgets(line, sizeof(line), fp);
    if (readLine != NULL) {
        /* Strip trailing newline if present */
        readLine[strcspn(readLine, "\r\n")] = '\0';
        inspect(readLine);
    }

    if (ferror(fp)) {
        perror("fgets");
        fclose(fp);
        return EXIT_FAILURE;
    }

    fclose(fp);
    return EXIT_SUCCESS;

    return 0;
}
