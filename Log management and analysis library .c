#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct Log{
    char user[20];
    char action[50];
    char date[20];
    char time[10];
    int code;  // 0 info, 1 warning, 2 error
};
int countErrorLogs(struct Log logs[], int n)
{
    int count = 0;
    for (int i = 0; i < n; i++) {
        if (logs[i].code==2) {
            count++;
        }
    }
    return count;
}
int countLoginLogs(struct Log logs[], int n) {
    int count = 0;
    for (int i = 0; i < n; i++) {
        if (logs[i].action=='login') {
            count++;
        }
    }
}
int countBlockedAttempts(struct Log logs[], int n) {
    int count = 0;
    for (int i = 0; i < n; i++) {
        if (logs[i].action=='blocked')
            count++;
    }
    return count;
}
void showLogStatistics(struct Log logs[], int n){
    int infoCount = 0 , warningCount = 0 , errorCount = 0 ;
    for (int i = 0 ; i < n ; i++){
        if (logs[i].code == 0)
            infoCount++ ;
        else if (logs[i].code == 1)
            warningCount++ ;
        else if (logs[i].code ==2)
            errorCount++ ;
    }
    printf("Log Statistics : \n");
    printf("Info logs : %d\n", infoCount);
    printf("Warning logs : %d\n", warningCount);
    printf("Error logs : %d\n", errorCount);
}
void sortLogsByDate(struct Log logs[], int n) {
    struct Log temp;
    int d1, m1, y1, d2, m2, y2;

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {

            // Convert date of logs[j]
            d1 = (logs[j].date[0] - '0') * 10 + (logs[j].date[1] - '0');
            m1 = (logs[j].date[3] - '0') * 10 + (logs[j].date[4] - '0');
            y1 = (logs[j].date[6] - '0') * 1000 +
                 (logs[j].date[7] - '0') * 100 +
                 (logs[j].date[8] - '0') * 10 +
                 (logs[j].date[9] - '0');

            // Convert date of logs[j+1]
            d2 = (logs[j + 1].date[0] - '0') * 10 + (logs[j + 1].date[1] - '0');
            m2 = (logs[j + 1].date[3] - '0') * 10 + (logs[j + 1].date[4] - '0');
            y2 = (logs[j + 1].date[6] - '0') * 1000 +
                 (logs[j + 1].date[7] - '0') * 100 +
                 (logs[j + 1].date[8] - '0') * 10 +
                 (logs[j + 1].date[9] - '0');

            // Compare year, month, day
            if (y1 > y2 ||
               (y1 == y2 && m1 > m2) ||
               (y1 == y2 && m1 == m2 && d1 > d2)) {

                temp = logs[j];
                logs[j] = logs[j + 1];
                logs[j + 1] = temp;
               }
        }
    }
}
// 1. The comparison function
int compareLogsByUser(const void *a, const void *b) {
    // Cast the void pointers to our Log struct type
    const struct Log *logA = (const struct Log *)a;
    const struct Log *logB = (const struct Log *)b;

    // Use strcmp to compare usernames alphabetically
    return strcmp(logA->user, logB->user);
}

// 2. The sorting function
void sortLogsByUser(struct Log logs[], int n) {
    qsort(logs, n, sizeof(struct Log), compareLogsByUser);
}
int detectSuspiciousActivity(struct Log logs[], int n, char user[]) {
    int errorCount = 0;
    const int THRESHOLD = 3;

    for (int i = 0; i < n; i++) {
        // 1. Check if the log belongs to the user we are interested in
        if (strcmp(logs[i].user, user) == 0) {

            // 2. Check if the action resulted in an error
            if (logs[i].code == 2) {
                errorCount++;
            }

            // 3. Early exit if threshold is met
            if (errorCount >= THRESHOLD) {
                return 1; // Suspicious
            }
        }
    }

    return 0; // Not suspicious
}
int dailyConnections(struct Log logs[], int n, char date[]){
    int count = 0 ;
    for (int i = 0 ; i < n ; i++){
        if (logs[i].action == 'login' && strcmp(logs[i].date , date) == 0){
            count++ ;
        }
    }
}
    float errorRate(struct Log logs[], int n) {
        // 1. Handle edge case: empty log array
        if (n <= 0) {
            return 0.0f;
        }

        int errorCount = 0;

        // 2. Count occurrences of code 2
        for (int i = 0; i < n; i++) {
            if (logs[i].code == 2) {
                errorCount++;
            }
        }
        return (float)errorCount / n;
    }