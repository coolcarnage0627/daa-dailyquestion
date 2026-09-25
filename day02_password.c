#include <stdio.h>
#include <string.h>

int main(void) {
    const char correct_password[] = "secret123";
    char password[100];

    do {
        printf("Enter password: ");
        if (scanf("%99s", password) != 1) {
            return 1;
        }
    } while (strcmp(password, correct_password) != 0);

    printf("Login successful!\n");
    return 0;
}