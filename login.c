
#include <stdio.h>
#include <string.h>

struct User {
    char username[30];
    char password[30];
};

int authenticate(struct User user, char username[], char password[]) {
    if (strcmp(user.username, username) == 0 &&
        strcmp(user.password, password) == 0) {
        return 1;
    }
    return 0;
}

int main(void) {
    struct User registered = {"admin", "Admin@123"};
    char username[30], password[30];

    printf("===== USER LOGIN SYSTEM =====\n");

    printf("Username: ");
    scanf("%29s", username);

    printf("Password: ");
    scanf("%29s", password);

    if (authenticate(registered, username, password)) {
        printf("\nLogin successful. Welcome, %s!\n", username);
    } else {
        printf("\nAuthentication failed. Invalid credentials.\n");
    }

    return 0;
}

