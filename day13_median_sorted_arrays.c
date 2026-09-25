#include <stdio.h>

int main(void) {
    int first_count;
    int second_count;

    printf("Enter sizes of the two arrays: ");
    if (scanf("%d %d", &first_count, &second_count) != 2 ||
        first_count < 0 || second_count < 0 || first_count + second_count == 0) {
        return 1;
    }

    int first[first_count];
    int second[second_count];
    printf("Enter the first sorted array: ");
    for (int index = 0; index < first_count; index++) {
        scanf("%d", &first[index]);
    }
    printf("Enter the second sorted array: ");
    for (int index = 0; index < second_count; index++) {
        scanf("%d", &second[index]);
    }

    int total = first_count + second_count;
    int merged[total];
    int first_index = 0;
    int second_index = 0;
    int merged_index = 0;
    while (first_index < first_count || second_index < second_count) {
        if (second_index == second_count ||
            (first_index < first_count && first[first_index] <= second[second_index])) {
            merged[merged_index++] = first[first_index++];
        } else {
            merged[merged_index++] = second[second_index++];
        }
    }

    double median;
    if (total % 2 == 1) {
        median = merged[total / 2];
    } else {
        median = (merged[total / 2 - 1] + merged[total / 2]) / 2.0;
    }
    printf("Median: %.2f\n", median);
    return 0;
}