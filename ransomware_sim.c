#include <stdio.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <time.h>

#define RECENT_SECONDS 600 // 10 minutes

int main(void) {
    DIR *dir;
    struct dirent *entry;
    struct stat fileStat;
    time_t now = time(NULL);

    int total = 0;
    int modifiedCount = 0;
    float percentage = 0.0f;

    dir = opendir("."); // "." scans the current folder
    if (dir == NULL) {
        printf("Unable to open current folder.\n");
        return 1;
    }

    printf("===== REAL FOLDER ACTIVITY MONITOR =====\n");
    printf("Scanning real files in the current folder...\n\n");

    while ((entry = readdir(dir)) != NULL) {
        // Skip "." and ".." system entries
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
            continue;

        // Check only regular files (skip subfolders)
        if (stat(entry->d_name, &fileStat) == 0 && S_ISREG(fileStat.st_mode)) {
            double secondsAgo = difftime(now, fileStat.st_mtime);
            int isRecent = (secondsAgo <= RECENT_SECONDS);

            printf("%-25s : %s\n",
                   entry->d_name,
                   isRecent ? "Recently Modified" : "Unchanged");

            total++;
            if (isRecent)
                modifiedCount++;
        }
    }

    closedir(dir);

    if (total == 0) {
        printf("\nNo files found in this folder.\n");
        return 0;
    }

    percentage = (modifiedCount * 100.0f) / total;

    printf("\n--- Activity Analysis ---\n");
    printf("Total files scanned   : %d\n", total);
    printf("Recently modified     : %d\n", modifiedCount);
    printf("Modification rate     : %.2f%%\n", percentage);

    if (percentage >= 70.0f) {
        printf("\nALERT: Suspicious bulk modification activity!\n");
    } else {
        printf("\nStatus: Activity is below the alert threshold.\n");
    }

    return 0;
}