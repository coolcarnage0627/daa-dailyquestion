#include <stdio.h>

int main(void) {
    char text[1000];
    int last_seen[256];
    int window_start = 0;
    int longest = 0;
    int longest_start = 0;

    printf("Enter a string: ");
    if (fgets(text, sizeof(text), stdin) == NULL) {
        return 1;
    }

    for (int index = 0; index < 256; index++) {
        last_seen[index] = -1;
    }

    for (int index = 0; text[index] != '\0'; index++) {
        unsigned char character = (unsigned char) text[index];
        if (character == '\n') {
            break;
        }
        if (last_seen[character] >= window_start) {
            window_start = last_seen[character] + 1;
        }
        last_seen[character] = index;
        if (index - window_start + 1 > longest) {
            longest = index - window_start + 1;
            longest_start = window_start;
        }
    }

    printf("Longest substring length: %d\n", longest);
    printf("Longest substring: ");
    for (int index = 0; index < longest; index++) {
        putchar(text[longest_start + index]);
    }
    putchar('\n');
    printf("Complexity: O(n) time and O(1) auxiliary space "
           "(fixed 256-character table).\n");
    return 0;
}
