#include <stdio.h>

int main(void) {
    int count;
    int target;

    printf("Enter array size and target: ");
    if (scanf("%d %d", &count, &target) != 2 || count < 2) {
        return 1;
    }

    int values[count];
    printf("Enter array elements: ");
    for (int index = 0; index < count; index++) {
        scanf("%d", &values[index]);
    }

    for (int left = 0; left < count - 1; left++) {
        for (int right = left + 1; right < count; right++) {
            if (values[left] + values[right] == target) {
                printf("[%d, %d]\n", left, right);
                return 0;
            }
        }
    }

    printf("No valid pair found.\n");
    return 0;
}