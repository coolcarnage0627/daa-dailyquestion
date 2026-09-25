#include <stdio.h>

int main(void) {
    int count;

    printf("Enter sorted array size: ");
    if (scanf("%d", &count) != 1 || count <= 0) {
        return 1;
    }

    int values[count];
    int squares[count];
    printf("Enter the sorted array: ");
    for (int index = 0; index < count; index++) {
        scanf("%d", &values[index]);
    }

    int left = 0;
    int right = count - 1;
    for (int output = count - 1; output >= 0; output--) {
        int left_square = values[left] * values[left];
        int right_square = values[right] * values[right];
        if (left_square > right_square) {
            squares[output] = left_square;
            left++;
        } else {
            squares[output] = right_square;
            right--;
        }
    }

    printf("Sorted squares: ");
    for (int index = 0; index < count; index++) {
        printf("%s%d", index == 0 ? "" : " ", squares[index]);
    }
    printf("\n");

    return 0;
}