#include <stdio.h>

int main(void) {
    int size;

    printf("Enter n: ");
    if (scanf("%d", &size) != 1 || size <= 0) {
        return 1;
    }

    for (int row = 0; row < size; row++) {
        for (int column = 0; column < size; column++) {
            if (row == 0 || row == size - 1 || column == 0 || column == size - 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    return 0;
}