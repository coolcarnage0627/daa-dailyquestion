#include <stdio.h>

int main(void) {
    int count;
    int value;
    int previous;
    int current_streak = 1;
    int longest_streak = 1;

    printf("Enter the number of temperatures: ");
    if (scanf("%d", &count) != 1 || count <= 0) {
        return 1;
    }

    scanf("%d", &previous);
    for (int index = 1; index < count; index++) {
        scanf("%d", &value);
        if (value > previous) {
            current_streak++;
        } else {
            current_streak = 1;
        }
        if (current_streak > longest_streak) {
            longest_streak = current_streak;
        }
        previous = value;
    }

    printf("Longest increasing streak: %d\n", longest_streak);
    return 0;
}