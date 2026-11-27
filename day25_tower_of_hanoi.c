#include <stdio.h>

void move_disks(int count, char source, char destination, char auxiliary) {
    if (count == 0) {
        return;
    }

    move_disks(count - 1, source, auxiliary, destination);
    printf("Move disk %d from %c to %c\n", count, source, destination);
    move_disks(count - 1, auxiliary, destination, source);
}

int main(void) {
    int count;
    printf("Enter number of disks (1-20): ");
    if (scanf("%d", &count) != 1 || count < 1 || count > 20) {
        fprintf(stderr, "The number of disks must be between 1 and 20.\n");
        return 1;
    }

    move_disks(count, 'A', 'C', 'B');
    printf("Minimum number of moves: 2^%d - 1\n", count);
    printf("Complexity: O(2^n) time and O(n) recursion-stack space.\n");
    return 0;
}
