
#include <stdio.h>
#include <stdlib.h>

struct User {
    int id;
    char name[50];
    char role[30];
};

void addRecord(void) {
    FILE *fp = fopen("users.dat", "ab");
    struct User u;

    if (fp == NULL) {
        printf("Unable to open file.\n");
        return;
    }

    printf("Enter user ID: ");
    scanf("%d", &u.id);

    printf("Enter name: ");
    scanf(" %49[^\n]", u.name);

    printf("Enter role: ");
    scanf(" %29[^\n]", u.role);

    fwrite(&u, sizeof(struct User), 1, fp);
    fclose(fp);

    printf("Record saved successfully.\n");
}

void displayRecords(void) {
    FILE *fp = fopen("users.dat", "rb");
    struct User u;

    if (fp == NULL) {
        printf("No records found.\n");
        return;
    }

    printf("\n--- USER RECORDS ---\n");

    while (fread(&u, sizeof(struct User), 1, fp) == 1) {
        printf("ID: %d | Name: %s | Role: %s\n",
               u.id, u.name, u.role);
    }

    fclose(fp);
}

void searchRecord(void) {
    FILE *fp = fopen("users.dat", "rb");
    struct User u;
    int id, found = 0;

    if (fp == NULL) {
        printf("No records found.\n");
        return;
    }

    printf("Enter ID to search: ");
    scanf("%d", &id);

    while (fread(&u, sizeof(struct User), 1, fp) == 1) {
        if (u.id == id) {
            printf("Record found:\n");
            printf("ID: %d\nName: %s\nRole: %s\n",
                   u.id, u.name, u.role);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Record not found.\n");

    fclose(fp);
}

int main(void) {
    int choice;

    do {
        printf("\n===== USER RECORD MANAGER =====\n");
        printf("1. Add Record\n");
        printf("2. Display Records\n");
        printf("3. Search Record\n");
        printf("0. Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1)
            return 1;

        switch (choice) {
            case 1: addRecord(); break;
            case 2: displayRecords(); break;
            case 3: searchRecord(); break;
            case 0: printf("Exiting program.\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 0);

    return 0;
}

