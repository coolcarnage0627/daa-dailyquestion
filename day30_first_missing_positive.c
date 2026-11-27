#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int count;
    printf("Enter array size: ");
    if (scanf("%d", &count) != 1 || count <= 0) {
        fprintf(stderr, "Invalid array size.\n");
        return 1;
    }
    if ((size_t) count > SIZE_MAX / sizeof(int)) {
        fprintf(stderr, "Array is too large.\n");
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

    for (int index = 0; index < count; index++) {
        while (values[index] >= 1 && values[index] <= count &&
               values[values[index] - 1] != values[index]) {
            int target = values[index] - 1;
            int temporary = values[index];
            values[index] = values[target];
            values[target] = temporary;
        }
    }

    long long missing = (long long) count + 1;
    for (int index = 0; index < count; index++) {
        if (values[index] != index + 1) {
            missing = (long long) index + 1;
            break;
        }
    }

    printf("First missing positive integer: %lld\n", missing);
    printf("Complexity: O(n) time and O(1) auxiliary space; "
           "the input array is rearranged in place.\n");
    free(values);
    return 0;
}
