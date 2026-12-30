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
     *
     * Rotational bias can range from 0 to squareDim-1.
     * top left point: colNum+rotBias
     * top right point: rowNum-rotBias
     * bottom left point: rowNum+rotBias
     * bottom right point: colNum-rotBias
     */
    size_t maxIndex = dimension-1-(squareDim-1);
    //printf("Checking for squares of dimension %d, overall dimension %d\n", squareDim, dimension);

    size_t squares = 0;
    size_t maxRotationalBias = squareDim-2;
    for (int rowNum=0; rowNum<=maxIndex; rowNum++) {
        for (int colNum=0; colNum<=maxIndex; colNum++) {
            for (int rotBias=0; rotBias<=maxRotationalBias; rotBias++) {

                int topLeftRow = rowNum;
                int topLeftCol = colNum + rotBias;
                int topRightRow = rowNum + rotBias;
                int topRightCol = colNum + squareDim - 1;
                int bottomLeftRow = rowNum + squareDim - 1 - rotBias;
                int bottomLeftCol = colNum;
                int bottomRightRow = rowNum + squareDim - 1;
                int bottomRightCol = colNum + squareDim - 1 - rotBias;

                // Check offsets are within bounds

                if ((topLeftCol > dimension-1) || (topRightRow > dimension-1) || (bottomLeftRow < 0) || (bottomRightCol < 0)) {
                    //printf("SKIP: Top-left: (%d, %d), Top-right: (%d, %d), Bottom-left: (%d, %d), Bottom-right: (%d, %d)\n", topLeftRow, topLeftCol, topRightRow, topRightCol, bottomLeftRow, bottomLeftCol, bottomRightRow, bottomRightCol);
                    continue;
                }
                
                //printf("Accessing row %d, col %d with rotational bias %d\n", rowNum, colNum, rotBias);
                //printf("Top-left: (%d, %d), Top-right: (%d, %d), Bottom-left: (%d, %d), Bottom-right: (%d, %d)\n", topLeftRow, topLeftCol, topRightRow, topRightCol, bottomLeftRow, bottomLeftCol, bottomRightRow, bottomRightCol);

                if (rows[topLeftRow][topLeftCol] == '#'                // Top-left
                    && rows[topRightRow][topRightCol] == '#'           // Top-right
                    && rows[bottomLeftRow][bottomLeftCol] == '#'       // Bottom-left
                    && rows[bottomRightRow][bottomRightCol] == '#') {  // Bottom-right
                        printf("SQUARE: Top-left: (%d, %d), Top-right: (%d, %d), Bottom-left: (%d, %d), Bottom-right: (%d, %d)\n", topLeftRow, topLeftCol, topRightRow, topRightCol, bottomLeftRow, bottomLeftCol, bottomRightRow, bottomRightCol);
                        squares++;
                }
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
}
