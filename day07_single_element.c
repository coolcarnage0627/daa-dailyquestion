#include <stdio.h>

int main(void) {
    int count;

    printf("Enter the sorted array size: ");
    if (scanf("%d", &count) != 1 || count <= 0 || count % 2 == 0) {
        return 1;
    }

    int values[count];
    printf("Enter the sorted array: ");
    for (int index = 0; index < count; index++) {
        scanf("%d", &values[index]);
    }

    int left = 0;
    int right = count - 1;
    while (left < right) {
        int middle = left + (right - left) / 2;
        if (middle % 2 == 1) {
            middle--;
        }
        if (values[middle] == values[middle + 1]) {
            left = middle + 2;
        } else {
            right = middle;
        }
    }

    printf("Single element: %d\n", values[left]);
    return 0;
}