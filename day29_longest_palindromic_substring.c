#include <stdio.h>
#include <string.h>

void expand_around_center(const char text[], int length, int left, int right,
                          int *best_start, int *best_length) {
    while (left >= 0 && right < length && text[left] == text[right]) {
        left--;
        right++;
    }

    int palindrome_length = right - left - 1;
    if (palindrome_length > *best_length) {
        *best_start = left + 1;
        *best_length = palindrome_length;
    }
}

int main(void) {
    char text[1000];
    printf("Enter a string: ");
    if (fgets(text, sizeof(text), stdin) == NULL) {
        fprintf(stderr, "Unable to read the string.\n");
        return 1;
    }

    size_t input_length = strlen(text);
    if (input_length > 0 && text[input_length - 1] == '\n') {
        text[input_length - 1] = '\0';
        input_length--;
    }

    int best_start = 0;
    int best_length = 0;
    int length = (int) input_length;
    for (int center = 0; center < length; center++) {
        expand_around_center(text, length, center, center,
                             &best_start, &best_length);
        expand_around_center(text, length, center, center + 1,
                             &best_start, &best_length);
    }

    printf("Longest palindromic substring: %.*s\n",
           best_length, text + best_start);
    printf("Length: %d\n", best_length);
    printf("Complexity: O(n^2) time and O(1) auxiliary space.\n");
    return 0;
}
