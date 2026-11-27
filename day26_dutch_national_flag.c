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

    printf("Enter %d values (each must be 0, 1, or 2): ", count);
    for (int index = 0; index < count; index++) {
        if (scanf("%d", &values[index]) != 1 ||
            values[index] < 0 || values[index] > 2) {
            fprintf(stderr, "Invalid input: only 0, 1, and 2 are allowed.\n");
            free(values);
            return 1;
        }
    }

    int low = 0;
    int current = 0;
    int high = count - 1;
    while (current <= high) {
        if (values[current] == 0) {
            int temporary = values[low];
            values[low] = values[current];
            values[current] = temporary;
            low++;
            current++;
        } else if (values[current] == 1) {
            current++;
        } else {
            int temporary = values[current];
            values[current] = values[high];
            values[high] = temporary;
            high--;
        }
    }

    printf("Sorted array: ");
    for (int index = 0; index < count; index++) {
        printf("%s%d", index == 0 ? "" : " ", values[index]);
    }
    putchar('\n');
    printf("Complexity: O(n) time and O(1) auxiliary space.\n");
    printf("Applications: sorting three categories; three-way quicksort "
           "partitioning around a pivot; grouping low/medium/high priorities.\n");

    free(values);
    return 0;
}
