#include <stdio.h>

int main(void) {
    int number;
    int seen[10] = {0};

    printf("Enter a 9-digit number: ");
    if (scanf("%d", &number) != 1 || number < 0) {
        return 1;
    }

    if (number == 0) {
        seen[0] = 1;
    }

    while (number > 0) {
        seen[number % 10] = 1;
        number /= 10;
    }

    for (int digit = 0; digit <= 9; digit++) {
        if (!seen[digit]) {
            printf("Missing digit: %d\n", digit);
            return 0;
        }
    }

    return 0;
}