#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int rows;
    int columns;
    printf("Enter parking layout rows and columns: ");
    if (scanf("%d %d", &rows, &columns) != 2 || rows <= 0 || columns <= 0) {
        fprintf(stderr, "Invalid parking layout dimensions.\n");
        return 1;
    }

    size_t row_count = (size_t) rows;
    size_t column_count = (size_t) columns;
    if (row_count > SIZE_MAX / column_count ||
        row_count * column_count > SIZE_MAX / sizeof(int)) {
        fprintf(stderr, "Parking layout is too large.\n");
        return 1;
    }

    size_t spot_count = row_count * column_count;
    int *spots = malloc(spot_count * sizeof(*spots));
    if (spots == NULL) {
        fprintf(stderr, "Unable to allocate memory for the parking layout.\n");
        return 1;
    }

    printf("Enter the layout row by row (0 = empty, 1 = occupied):\n");
    for (size_t index = 0; index < spot_count; index++) {
        if (scanf("%d", &spots[index]) != 1 ||
            (spots[index] != 0 && spots[index] != 1)) {
            fprintf(stderr, "Each spot must be 0 (empty) or 1 (occupied).\n");
            free(spots);
            return 1;
        }
    }

    size_t available = 0;
    while (available < spot_count && spots[available] != 0) {
        available++;
    }

    if (available == spot_count) {
        printf("No available parking spot.\n");
    } else {
        spots[available] = 1;
        size_t row = available / column_count;
        size_t column = available % column_count;
        printf("Car parked at row %zu, column %zu (0-based indexing).\n",
               row, column);
        printf("Updated parking layout:\n");
        for (size_t index = 0; index < spot_count; index++) {
            printf("%d%s", spots[index],
                   (index + 1) % column_count == 0 ? "\n" : " ");
        }
    }

    printf("Complexity: O(rows * columns) time and O(1) auxiliary space "
           "beyond the stored layout.\n");
    free(spots);
    return 0;
}
