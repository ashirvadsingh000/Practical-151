
#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main(void) {
    char password[100];
    int upper = 0, lower = 0, digit = 0, special = 0;
    int score = 0;
    size_t i, len;

    printf("Enter password: ");
    if (scanf("%99s", password) != 1) {
        printf("Invalid input.\n");
        return 1;
    }

    len = strlen(password);

    for (i = 0; i < len; i++) {
        unsigned char ch = (unsigned char)password[i];

        if (isupper(ch))
            upper = 1;
        else if (islower(ch))
            lower = 1;
        else if (isdigit(ch))
            digit = 1;
        else
            special = 1;
    }

    if (len >= 8) score++;
    if (upper) score++;
    if (lower) score++;
    if (digit) score++;
    if (special) score++;

    printf("\nPassword Analysis\n");
    printf("Length: %zu\n", len);
    printf("Uppercase: %s\n", upper ? "Yes" : "No");
    printf("Lowercase: %s\n", lower ? "Yes" : "No");
    printf("Digit: %s\n", digit ? "Yes" : "No");
    printf("Special character: %s\n", special ? "Yes" : "No");

    if (score <= 2)
        printf("Strength: Weak\n");
    else if (score <= 4)
        printf("Strength: Moderate\n");
    else
        printf("Strength: Strong\n");

    return 0;
}

