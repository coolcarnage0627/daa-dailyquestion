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
    while (left < right) {
        while (left < right && values[left] % 2 == 0) {
            left++;
        }
        while (left < right && values[right] % 2 != 0) {
            right--;
        }
        if (left < right) {
            int temporary = values[left];
            values[left] = values[right];
            values[right] = temporary;
            left++;
            right--;
        }
    }

    printf("Even numbers followed by odd numbers: ");
    for (int index = 0; index < count; index++) {
        printf("%s%d", index == 0 ? "" : " ", values[index]);
    }
    putchar('\n');
    printf("Complexity: O(n) time and O(1) auxiliary space; "
           "the order within each group is not preserved.\n");

    free(values);
    return 0;
}
