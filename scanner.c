
#include <stdio.h>
#include <string.h>

#define PATTERN_COUNT 3

int main(void) {
    const char *patterns[PATTERN_COUNT] = {
        "SUSPICIOUS_TEST_STRING",
        "UNKNOWN_EXECUTION_COMMAND",
        "UNSAFE_TEST_PAYLOAD"
    };

    char filename[100];
    char line[500];
    int lineNumber = 0;
    int found = 0;
    int i;

    FILE *fp;

    printf("===== FILE SIGNATURE SCANNER =====\n");
    printf("Enter text file name: ");
    scanf("%99s", filename);

    fp = fopen(filename, "r");

    if (fp == NULL) {
        printf("Unable to open file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        lineNumber++;

        for (i = 0; i < PATTERN_COUNT; i++) {
            if (strstr(line, patterns[i]) != NULL) {
                printf("Match found: %s\n", patterns[i]);
                printf("Line number: %d\n", lineNumber);
                found = 1;
            }
        }
    }

    fclose(fp);

    printf("\n--- Scan Summary ---\n");

    if (found)
        printf("Warning: Suspicious test pattern detected.\n");
    else
        printf("No predefined test patterns detected.\n");

    return 0;
}

