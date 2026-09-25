#include <stdio.h>
#include <stdlib.h>

int compare_integers(const void *first, const void *second) {
    int first_value = *(const int *) first;
    int second_value = *(const int *) second;
    return (first_value > second_value) - (first_value < second_value);
}

int main(void) {
    int first_count;
    int second_count;

    printf("Enter sizes of the two arrays: ");
    if (scanf("%d %d", &first_count, &second_count) != 2 ||
        first_count <= 0 || second_count <= 0) {
        return 1;
    }

    int first[first_count];
    int second[second_count];
    printf("Enter the first array: ");
    for (int index = 0; index < first_count; index++) {
        scanf("%d", &first[index]);
    }
    printf("Enter the second array: ");
    for (int index = 0; index < second_count; index++) {
        scanf("%d", &second[index]);
    }

    qsort(first, first_count, sizeof(int), compare_integers);
    qsort(second, second_count, sizeof(int), compare_integers);

    int first_index = 0;
    int second_index = 0;
    int smallest_difference = abs(first[0] - second[0]);
    while (first_index < first_count && second_index < second_count) {
        int difference = abs(first[first_index] - second[second_index]);
        if (difference < smallest_difference) {
            smallest_difference = difference;
        }
        if (first[first_index] < second[second_index]) {
            first_index++;
        } else {
            second_index++;
        }
    }

    printf("Smallest difference: %d\n", smallest_difference);
    return 0;
}