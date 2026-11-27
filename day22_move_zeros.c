#include <stdio.h>
#include <stdlib.h>

void move_zeros_normal(int values[], int count) {
    for (int index = 0; index < count; index++) {
        if (values[index] == 0) {
            int next_nonzero = index + 1;
            while (next_nonzero < count && values[next_nonzero] == 0) {
                next_nonzero++;
            }
            if (next_nonzero == count) {
                return;
            }
            int nonzero_value = values[next_nonzero];
            while (next_nonzero > index) {
                values[next_nonzero] = values[next_nonzero - 1];
                next_nonzero--;
            }
            values[index] = nonzero_value;
        }
    }
}

void move_zeros_optimal(int values[], int count) {
    int next_nonzero_position = 0;
    for (int index = 0; index < count; index++) {
        if (values[index] != 0) {
            values[next_nonzero_position] = values[index];
            next_nonzero_position++;
        }
    }
    while (next_nonzero_position < count) {
        values[next_nonzero_position] = 0;
        next_nonzero_position++;
    }
}

void print_array(const int values[], int count) {
    for (int index = 0; index < count; index++) {
        printf("%s%d", index == 0 ? "" : " ", values[index]);
    }
    putchar('\n');
}

int main(void) {
    int count;
    printf("Enter array size: ");
    if (scanf("%d", &count) != 1 || count <= 0) {
        fprintf(stderr, "Invalid array size.\n");
        return 1;
    }

    int *normal = malloc((size_t) count * sizeof(*normal));
    int *optimal = malloc((size_t) count * sizeof(*optimal));
    if (normal == NULL || optimal == NULL) {
        fprintf(stderr, "Unable to allocate memory for the arrays.\n");
        free(normal);
        free(optimal);
        return 1;
    }

    printf("Enter %d integers: ", count);
    for (int index = 0; index < count; index++) {
        if (scanf("%d", &normal[index]) != 1) {
            fprintf(stderr, "Invalid array input.\n");
            free(normal);
            free(optimal);
            return 1;
        }
        optimal[index] = normal[index];
    }

    move_zeros_normal(normal, count);
    move_zeros_optimal(optimal, count);

    printf("Normal approach:  ");
    print_array(normal, count);
    printf("  Complexity: O(n^2) time, O(1) extra space.\n");
    printf("Optimal approach: ");
    print_array(optimal, count);
    printf("  Complexity: O(n) time, O(1) extra space.\n");

    free(normal);
    free(optimal);
    return 0;
}
