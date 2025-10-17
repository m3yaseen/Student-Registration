#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

int main() {
    printf("Content-Type: text/html\n\n");

    char input[1024];
    fgets(input, sizeof(input), stdin);

    // Extract student names from input
    char *token = strtok(input, "&");

    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    char timestamp[64];
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", t);

    FILE *file = fopen("attendance.txt", "a");

    printf("<html><body><h2>Attendance Marked</h2><ul>");

    while (token != NULL) {
        char student[100];
        sscanf(token, "student=%s", student);
        // Replace '+' with space (URL encoding)
        for (int i = 0; student[i]; i++) {
            if (student[i] == '+') student[i] = ' ';
        }

        if (file) {
            fprintf(file, "%s - %s\n", student, timestamp);
        }

        printf("<li>%s</li>", student);

        token = strtok(NULL, "&");
    }

    printf("</ul><a href='index.html'>Back</a></body></html>");

    if (file) fclose(file);

    return 0;
}
