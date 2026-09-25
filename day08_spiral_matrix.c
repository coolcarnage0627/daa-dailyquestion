#include <stdio.h>

int main(void) {
    int rows;
    int columns;

    printf("Enter rows and columns: ");
    if (scanf("%d %d", &rows, &columns) != 2 || rows <= 0 || columns <= 0) {
        return 1;
    }

    int matrix[rows][columns];
    printf("Enter matrix elements: ");
    for (int row = 0; row < rows; row++) {
        for (int column = 0; column < columns; column++) {
            scanf("%d", &matrix[row][column]);
        }
    }

    int top = 0;
    int bottom = rows - 1;
    int left = 0;
    int right = columns - 1;
    int first = 1;

    printf("Spiral order: [");
    while (top <= bottom && left <= right) {
        for (int column = left; column <= right; column++) {
            printf("%s%d", first ? "" : ", ", matrix[top][column]);
            first = 0;
        }
        top++;

        for (int row = top; row <= bottom; row++) {
            printf(", %d", matrix[row][right]);
        }
        right--;

        if (top <= bottom) {
            for (int column = right; column >= left; column--) {
                printf(", %d", matrix[bottom][column]);
            }
            bottom--;
        }

        if (left <= right) {
            for (int row = bottom; row >= top; row--) {
                printf(", %d", matrix[row][left]);
            }
            left++;
        }
    }
    printf("]\n");

    return 0;
}