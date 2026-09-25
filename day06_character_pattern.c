#include <stdio.h>

int main(void) {
    int size;

    printf("Enter n: ");
    if (scanf("%d", &size) != 1 || size <= 0 || size > 26) {
        return 1;
    }

    for (int row = 0; row < size; row++) {
        for (int column = 0; column < size; column++) {
            printf("%c", 'A' + row + column);
            if (column + 1 < size) {
                printf(" ");
            }
        }
        printf("\n");
    }

    return 0;
}