#include <ctype.h>
#include <stdio.h>
#include <string.h>

int is_special(char character) {
    return character == '@' || character == '#' || character == '%' ||
           character == '&' || character == '?';
}

int main(void) {
    int test_cases;

    printf("Enter number of passwords: ");
    if (scanf("%d", &test_cases) != 1 || test_cases < 0) {
        return 1;
    }
    getchar();

    for (int test = 0; test < test_cases; test++) {
        char password[1000];
        if (fgets(password, sizeof(password), stdin) == NULL) {
            return 1;
        }

        password[strcspn(password, "\n")] = '\0';
        size_t length = strlen(password);
        int has_lowercase = 0;
        int has_uppercase_inside = 0;
        int has_digit_inside = 0;
        int has_special_inside = 0;

        for (size_t index = 0; index < length; index++) {
            char character = password[index];
            if (islower((unsigned char) character)) {
                has_lowercase = 1;
            }
            if (index > 0 && index + 1 < length) {
                has_uppercase_inside |= isupper((unsigned char) character);
                has_digit_inside |= isdigit((unsigned char) character);
                has_special_inside |= is_special(character);
            }
        }

        int secure = length >= 10 && has_lowercase && has_uppercase_inside &&
                     has_digit_inside && has_special_inside;
        printf("%s\n", secure ? "YES" : "NO");
    }

    return 0;
}