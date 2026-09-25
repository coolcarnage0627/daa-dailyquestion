#include <stdio.h>

int main(void) {
    int count;

    printf("Enter array size: ");
    if (scanf("%d", &count) != 1 || count <= 0) {
        return 1;
    }

    printf("Enter array elements: ");
    for (int index = 0; index < count; index++) {
        int value;
        scanf("%d", &value);
        printf("%s%d", index == 0 ? "" : " ", value * value);
    }
    printf("\n");

    return 0;
}