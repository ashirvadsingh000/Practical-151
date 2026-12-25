
#include <stdio.h>
#include <stdint.h>

uint32_t calculateChecksum(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    uint32_t hash = 2166136261u;
    int ch;

    if (fp == NULL)
        return 0;

    while ((ch = fgetc(fp)) != EOF) {
        hash ^= (unsigned char)ch;
        hash *= 16777619u;
    }

    fclose(fp);
    return hash;
}

int main(void) {
    char filename[100];
    int choice;
    uint32_t current, stored;

    printf("===== FILE INTEGRITY MONITOR =====\n");
    printf("Enter file name: ");
    scanf("%99s", filename);

    current = calculateChecksum(filename);

    if (current == 0) {
        printf("Unable to read file or checksum unavailable.\n");
        return 1;
    }

    printf("\n1. Save baseline checksum\n");
    printf("2. Verify file integrity\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    if (choice == 1) {
        FILE *fp = fopen("baseline.dat", "w");

        if (fp == NULL) {
            printf("Unable to save baseline.\n");
            return 1;
        }

        fprintf(fp, "%u", current);
        fclose(fp);

        printf("Baseline saved successfully.\n");
        printf("Checksum: %u\n", current);
    } else if (choice == 2) {
        FILE *fp = fopen("baseline.dat", "r");

        if (fp == NULL) {
            printf("Baseline not found. Save it first.\n");
            return 1;
        }

        if (fscanf(fp, "%u", &stored) != 1) {
            printf("Invalid baseline file.\n");
            fclose(fp);
            return 1;
        }

        fclose(fp);

        printf("Stored checksum : %u\n", stored);
        printf("Current checksum: %u\n", current);

        if (stored == current)
            printf("Status: File is unchanged.\n");
        else
            printf("WARNING: File modification detected!\n");
    } else {
        printf("Invalid choice.\n");
    }

    return 0;
}

