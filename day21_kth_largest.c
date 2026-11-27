#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int compare_descending(const void *first, const void *second) {
    int first_value = *(const int *) first;
    int second_value = *(const int *) second;
    return (first_value < second_value) - (first_value > second_value);
}

void sift_down(int heap[], int size, int root) {
    while (root * 2 + 1 < size) {
        int child = root * 2 + 1;
        if (child + 1 < size && heap[child + 1] < heap[child]) {
            child++;
        }
        if (heap[root] <= heap[child]) {
            return;
        }
        int temporary = heap[root];
        heap[root] = heap[child];
        heap[child] = temporary;
        root = child;
    }
}

int kth_largest_with_sorting(const int values[], int count, int k, int *result) {
    int *copy = malloc((size_t) count * sizeof(*copy));
    if (copy == NULL) {
        return 0;
    }
    for (int index = 0; index < count; index++) {
        copy[index] = values[index];
    }
    qsort(copy, (size_t) count, sizeof(*copy), compare_descending);
    *result = copy[k - 1];
    free(copy);
    return 1;
}

int kth_largest_with_heap(const int values[], int count, int k, int *result) {
    int *heap = malloc((size_t) k * sizeof(*heap));
    if (heap == NULL) {
        return 0;
    }

    for (int index = 0; index < k; index++) {
        heap[index] = values[index];
    }
    for (int index = k / 2; index > 0; index--) {
        sift_down(heap, k, index - 1);
    }

    for (int index = k; index < count; index++) {
        if (values[index] > heap[0]) {
            heap[0] = values[index];
            sift_down(heap, k, 0);
        }
    }

    *result = heap[0];
    free(heap);
    return 1;
}

int kth_largest_quickselect(int values[], int count, int k, int *result) {
    int target = k - 1;
    int left = 0;
    int right = count - 1;

    while (left <= right) {
        int pivot_index = left + rand() % (right - left + 1);
        int pivot = values[pivot_index];
        int lower = left;
        int current = left;
        int upper = right;

        while (current <= upper) {
            if (values[current] > pivot) {
                int temporary = values[lower];
                values[lower] = values[current];
                values[current] = temporary;
                lower++;
                current++;
            } else if (values[current] < pivot) {
                int temporary = values[current];
                values[current] = values[upper];
                values[upper] = temporary;
                upper--;
            } else {
                current++;
            }
        }

        if (target < lower) {
            right = lower - 1;
        } else if (target > upper) {
            left = upper + 1;
        } else {
            *result = values[target];
            return 1;
        }
    }
    return 0;
}

int main(void) {
    int count;
    int k;

    printf("Enter array size and k: ");
    if (scanf("%d %d", &count, &k) != 2 || count <= 0 ||
        k <= 0 || k > count) {
        fprintf(stderr, "Invalid array size or k.\n");
        return 1;
    }

    int *values = malloc((size_t) count * sizeof(*values));
    int *quickselect_values = malloc((size_t) count * sizeof(*quickselect_values));
    if (values == NULL || quickselect_values == NULL) {
        fprintf(stderr, "Unable to allocate memory for the array.\n");
        free(values);
        free(quickselect_values);
        return 1;
    }

    printf("Enter %d integers: ", count);
    for (int index = 0; index < count; index++) {
        if (scanf("%d", &values[index]) != 1) {
            fprintf(stderr, "Invalid array input.\n");
            free(values);
            free(quickselect_values);
            return 1;
        }
        quickselect_values[index] = values[index];
    }

    int sorted_result;
    int heap_result;
    int quickselect_result;
    srand((unsigned int) time(NULL));

    if (!kth_largest_with_sorting(values, count, k, &sorted_result) ||
        !kth_largest_with_heap(values, count, k, &heap_result) ||
        !kth_largest_quickselect(quickselect_values, count, k,
                                 &quickselect_result)) {
        fprintf(stderr, "Unable to compute the kth largest element.\n");
        free(values);
        free(quickselect_values);
        return 1;
    }

    printf("%dth largest with sorting: %d\n", k, sorted_result);
    printf("%dth largest with a size-k min-heap: %d\n", k, heap_result);
    printf("%dth largest with randomized quickselect: %d\n",
           k, quickselect_result);
    printf("Sorting: typically O(n log n) time, O(n) extra space "
           "for the preserved copy.\n");
    printf("Size-k min-heap: O(n log k) time, O(k) extra space.\n");
    printf("Quickselect: expected O(n) time, worst-case O(n^2), "
           "O(1) auxiliary space.\n");

    free(values);
    free(quickselect_values);
    return 0;
}
