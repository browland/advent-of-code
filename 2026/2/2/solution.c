#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int reds = 0;
int oranges = 0;
int yellows = 0;
int greens = 0;
int blues = 0;
int violets = 0;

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

int diff(char c1, char c2) {
    if (c1 == c2) {
        return 6;
    }

    size_t startIndex = aindex(c1);
    size_t endIndex = aindex(c2);

    if (startIndex == -1 || endIndex == -1) {
        printf("unexpected char %c or %c\n", c1, c2);
        exit(-1);
    }

    int diff = endIndex - startIndex;
    if (diff > 0) {
        printf("inc by diff %d, c1:%c, c2:%c\n", diff, c1, c2);
        return diff;
    }
    else {
        printf("inc by negative diff\n");
        return 6 + diff;
    }
}


void collect(char *chars) {
    char c;
    for (int i=0; i<strlen(chars); i++) {
        c = chars[i];
        if (c == 'r') reds++;
        else if (c == 'o') oranges++;
        else if (c == 'y') yellows++;
        else if (c == 'g') greens++;
        else if (c == 'b') blues++;
        else if (c == 'v') violets++;
        else {
            printf("unexpected char %c\n", c);
            exit(-1);
        }

    }

    printf("Reds: %d\n", reds);
    printf("Oranges: %d\n", oranges);
    printf("Yellows: %d\n", yellows);
    printf("Greens: %d\n", greens);
    printf("Blues: %d\n", blues);
    printf("Violets: %d\n", violets);
}

void bestRoute() {
    int distance = 0;
    // We start on red, so use all the reds up first - r to r is 6 steps, so:
    distance= 6*reds;

    // We're now on a red - the next best move is 5 steps away: violet
    // Moving to a violet is 5 steps, and then each remaining violet is 6 steps each
    distance += 5;
    violets--;

    distance += (violets*6);

    // We're now on a violet - the next best move is 5 steps away: blue
    // Similar approach to above.
    distance += 5;
    blues--;

    distance += (blues*6);

    // We're now on a blue - the next best move is 5 steps away: green
    // Similar approach to above.
    distance += 5;
    greens--;

    distance += (greens*6);

    // We're now on a green - the next best move is 4 steps away: orange (there are no yellows)
    // Similar approach to above.
    distance += 4;
    oranges--;

    distance += (oranges*6);

    printf("Best route: %d\n", distance);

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
        collect(readLine);
        bestRoute();
    }

    if (ferror(fp)) {
        perror("fgets");
        fclose(fp);
        return EXIT_FAILURE;
    }

    fclose(fp);
    return EXIT_SUCCESS;
}
