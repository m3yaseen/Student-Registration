#include <stdio.h>

int main() {
    FILE *file = fopen("attendance.txt", "r");

    printf("Content-Type: text/html\n\n");
    printf("<html><body>");
    printf("<h1>Attendance Records</h1>");
    printf("<table border='1'><tr><th>Student</th><th>Date & Time</th></tr>");

    if (file != NULL) {
        char line[256];
        while (fgets(line, sizeof(line), file)) {
            char name[100], time[100];
            sscanf(line, "%[^-] - %[^\n]", name, time);
            printf("<tr><td>%s</td><td>%s</td></tr>", name, time);
        }
        fclose(file);
    } else {
        printf("<p>No records yet.</p>");
    }

    printf("</table>");
    printf("<br><a href='index.html'>Go Back</a>");
    printf("</body></html>");

    return 0;
}
