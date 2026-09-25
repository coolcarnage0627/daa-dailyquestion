#include <stdio.h>

int main(void) {
    unsigned int number;
    int ones = 0;
    int zeros = 0;
    int consecutive_ones = 0;
    int longest_consecutive_ones = 0;

    printf("Enter a non-negative integer: ");
    if (scanf("%u", &number) != 1) {
        return 1;
    }

    if (number == 0) {
        zeros = 1;
    }

    while (number > 0) {
        if (number & 1U) {
            ones++;
            consecutive_ones++;
            if (consecutive_ones > longest_consecutive_ones) {
                longest_consecutive_ones = consecutive_ones;
            }
        } else {
            zeros++;
            consecutive_ones = 0;
        }
        number >>= 1;
    }

    printf("Number of 1s: %d\n", ones);
    printf("Number of 0s: %d\n", zeros);
    printf("Longest consecutive 1s: %d\n", longest_consecutive_ones);
    return 0;
}