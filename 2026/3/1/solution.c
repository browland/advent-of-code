#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int dimension = 0;

void findDimension(char *line) {
    dimension = strlen(line);
}

int checkSquare(char **rows, int squareDim) {
    /* What's the max offset the square can start from in each row or col?
     * For a 2*2 square: 
     * In dimension 2, can access offset 0 only
     * In dimension 3: can access offset 0, 1.
     * Max offset: dimension-1-(squareDim-1)
     */
    size_t maxIndex = dimension-1-(squareDim-1);
    printf("Checking for squares of dimension %d, overall dimension %d\n", squareDim, dimension);

    size_t squares = 0;
    for (int rowNum=0; rowNum<=maxIndex; rowNum++) {
        for (int colNum=0; colNum<=maxIndex; colNum++) {
            //printf("Accessing row %d, col %d\n", rowNum, colNum);

            if (rows[rowNum][colNum] == '#' && rows[rowNum][colNum+squareDim-1] == '#'
                    && rows[rowNum+squareDim-1][colNum] == '#' && rows[rowNum+squareDim-1][colNum+squareDim-1] == '#') {
                squares++;
            }
        }
    }

    return squares;

}

int checkSquares(char **rows) {
    const size_t maxSquare = dimension;
    size_t totalSquares = 0;

    for (int squareDim=2; squareDim<=maxSquare; squareDim++) {
        totalSquares+=checkSquare(rows, squareDim);
    }

    return totalSquares;
}

int main() {
    FILE *fp = fopen("input.txt", "r");
    if (!fp) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    char line[1500];
    char *readLine = fgets(line, sizeof(line), fp);

    char **rows = NULL;

    size_t rowIx = 0;
    while (readLine != NULL) {
        /* Strip trailing newline if present */
        readLine[strcspn(readLine, "\r\n")] = '\0';

        if (dimension == 0) {
            findDimension(readLine);
            printf("Dimension: %d\n", dimension);

            rows = malloc(dimension * sizeof(char*));
            if (rows == NULL) {
                printf("failed to alloc\n");
                return EXIT_FAILURE;
            }
        }

        /* Store copied line in rows */
        rows[rowIx] = strdup(readLine);


        /* Read next line */
        readLine = fgets(line, sizeof(line), fp);
        rowIx++;
    }

    const size_t rowCount = rowIx;

    /* Check the rows were read ok */
    for (int i=0; i<rowCount; i++) {
        printf("%s\n", rows[i]);
    }

    size_t totalSquares = checkSquares(rows);
    printf("squares: %zu\n", totalSquares);

    if (ferror(fp)) {
        perror("fgets");
        fclose(fp);
        return EXIT_FAILURE;
    }

    fclose(fp);
    return EXIT_SUCCESS;

    return 0;
}
