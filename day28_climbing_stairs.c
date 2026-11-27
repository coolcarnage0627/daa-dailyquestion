#include <stdio.h>

int main(void) {
    int steps;
    printf("Enter number of steps (0-92): ");
    if (scanf("%d", &steps) != 1 || steps < 0 || steps > 92) {
        fprintf(stderr, "Number of steps must be between 0 and 92.\n");
        return 1;
    }

    unsigned long long two_steps_back = 1;
    unsigned long long one_step_back = 1;
    for (int step = 2; step <= steps; step++) {
        unsigned long long ways = two_steps_back + one_step_back;
        two_steps_back = one_step_back;
        one_step_back = ways;
    }

    printf("Distinct ways to climb %d steps: %llu\n", steps, one_step_back);
    printf("Complexity: O(n) time and O(1) auxiliary space.\n");
    return 0;
}
