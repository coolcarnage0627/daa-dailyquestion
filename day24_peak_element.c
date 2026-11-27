#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int count;
    printf("Enter array size: ");
    if (scanf("%d", &count) != 1 || count <= 0) {
        fprintf(stderr, "Invalid array size.\n");
        return 1;
    }

    int *values = malloc((size_t) count * sizeof(*values));
    if (values == NULL) {
        fprintf(stderr, "Unable to allocate memory for the array.\n");
        return 1;
    }

    printf("Enter %d integers: ", count);
    for (int index = 0; index < count; index++) {
        if (scanf("%d", &values[index]) != 1) {
            fprintf(stderr, "Invalid array input.\n");
            free(values);
            return 1;
        }
    }

    int left = 0;
    int right = count - 1;
    /* LeetCode guarantees that adjacent values are different. */
    while (left < right) {
        int middle = left + (right - left) / 2;
        if (values[middle] > values[middle + 1]) {
            right = middle;
        } else {
            left = middle + 1;
        }
    }

    printf("Peak element: %d at index %d\n", values[left], left);
    printf("Complexity: O(log n) time and O(1) auxiliary space.\n");
    free(values);
    return 0;
}
