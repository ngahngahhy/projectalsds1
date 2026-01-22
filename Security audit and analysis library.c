#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "Encryption and decryption library.h"
struct User{
    char name[20];
    char password[20];
    int role; // 0: user, 1: admin
    int state; // 0: active, 1: blocked
};
int countUppercase(char text[]) {
    int count = 0;
    for (int i = 0; text[i] != '\0'; i++) {
        if (text[i] >= 'A' && text[i] <= 'Z') {
            count++;
        }
    }
    return count;
}
int countLowercase(char text[]) {
    int count = 0;
    for (int i = 0; text[i] != '\0'; i++) {
        if (text[i] >= 'a' && text[i] <= 'z') {
            count++;
        }
    }
    return count;
}
int countDigits(char text[]){
    int count = 0;
    for (int i = 0; text[i] != '\0'; i++) {
        if (text[i] >= '0' && text[i] <= '9') {
            count++;
        }
    }
    return count;
}
float percentUppercase(char text[]) {
    int l=0;
    float p;
    while (text[l]!='\0') {
        l=l+1;
    }
    if (l==0){return 0;}
    p=(float)countUppercase(text)/l *100;
    return p;
}
int textLength(char text[]) {
    int l=0;
    while (text[l]!='\0' && text[l]!='\n') {
        l=l+1;
    }
    return l;
}
void displayTextStats(char text[]) {
    int i = 0;
    int words = 0;

    while (text[i] != '\0') {
        if (text[i] != ' ' && (i == 0 || text[i-1] == ' ')) {
            words++;
        }
        i++;
    }

    printf("TEXT LENGTH IS : %d\n", textLength(text));
    printf("NUMBER OF UPPERCASES : %d\n", countUppercase(text));
    printf("NUMBER OF LOWERCASES : %d\n", countLowercase(text));
    printf("NUMBER OF DIGITS : %d\n", countDigits(text));
    printf("NUMBER OF WORDS : %d\n", words);
}
int containsSymbol(char text[]) {
    int i = 0;
    while (text[i] != '\0') {
        if (
            !(text[i] >= 'A' && text[i] <= 'Z') &&
            !(text[i] >= 'a' && text[i] <= 'z') &&
            !(text[i] >= '0' && text[i] <= '9') &&
            text[i] != ' '
        ) {
            return 1;   // special character found
        }
        i++;
    }
    return 0;   // no special character
}
int veryStrongPassword(char pass[]) {
    if (textLength(pass)>=8 && countDigits(pass)>=1 && countLowercase(pass)>=1 && countUppercase(pass)>=1 && containsSymbol(pass)==1) {
        return 1;
    }
    else {
        return 0;
    }
}
void generateKey(int length, char key[]) {
    const char chars[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
    int Size = strlen(chars);

    srand(time(NULL)); // seed random generator

    for (int i = 0; i < length; i++) {
        key[i] = chars[rand() % Size];
    }

    key[length] = '\0'; // string terminator
    for (int i=0;i<length;i++) {
        printf("%c", key[i]);
    }
}
void generateRandomPassword(int length, char pass[]) {
    srand(time(NULL));  // seed random generator

    for (int i = 0; i < length; i++) {
        pass[i] = 33 + rand() % 94; // printable ASCII: 33 ('!') to 126 ('~')
    }
    pass[length] = '\0'; // string terminator
    for (int i=0;i<length;i++) {
        printf("%c", pass[i]);
    }
}
int isHexKey(char key[]) {
    int i = 0;
    if (key[0] == '\0') // empty string is not valid
        return 0;

    while (key[i] != '\0') {
        char c = key[i];
        if (!((c >= '0' && c <= '9') ||
              (c >= 'A' && c <= 'F') ||
              (c >= 'a' && c <= 'f'))) {
            return 0; // invalid character found
              }
        i++;
    }
    return 1; // all characters valid
}
int passwordScore(char pass[]){
    int score=0;
    if (textLength(pass)>=8 ) {
        score=score+20;
    }
    if (countUppercase(pass)>=1) {
        score=score+20;
    }
    if (countLowercase(pass)>=1) {
        score=score+20;
    }
    if (countDigits(pass)>=1) {
        score=score+20;
    }
    if (containsSymbol(pass)==1) {
        score=score+20;
    }
    return score;
}
float averageScore(struct User users[], int n) {
    float sum=0;
    for (int i=0; i<n; i++) {
        sum=sum+passwordScore(users[i].password);
    }
    return sum/n;
}
void displaySecurityReport(struct User users[], int n) {
    if (n <= 0) {
        printf("No users available.\n");
        return;
    }

    int totalUsers = n;
    int totalAdmins = 0;
    int totalActive = 0;
    int totalBlocked = 0;

    for (int i = 0; i < n; i++) {
        if (users[i].role == 1) totalAdmins++;
        if (users[i].state == 0) totalActive++;
        else totalBlocked++;
    }

    float avgScore = averageScore(users, n);

    printf("----- GLOBAL SECURITY REPORT -----\n");
    printf("Total users       : %d\n", totalUsers);
    printf("Admins            : %d\n", totalAdmins);
    printf("Normal users      : %d\n", totalUsers - totalAdmins);
    printf("Active accounts   : %d\n", totalActive);
    printf("Blocked accounts  : %d\n", totalBlocked);
    printf("Average pass score: %.2f%%\n", avgScore);
}
void swapUsers(struct User *a, struct User *b) {
    struct User temp = *a;
    *a = *b;
    *b = temp;
}

void top3Passwords(struct User users[], int n) {
    if (n <= 0) {
        printf("No users.\n");
        return;
    }

    // sort users by password score (descending)
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (passwordScore(users[j].password) > passwordScore(users[i].password)) {
                swapUsers(&users[i], &users[j]);
            }
        }
    }

    printf("Top 3 passwords:\n");
    for (int i = 0; i < 3 && i < n; i++) {
        printf("%d. %s (Score: %d)\n", i + 1, users[i].name, passwordScore(users[i].password));
    }
}
int countStrongUsers(struct User users[], int n) {
    int count=0;
    for (int i = 0; i < n; i++) {
        if (passwordScore(users[i].password)>=80) {
            count++;
        }
    }
    return count;
}
int checkEmailFormat(char email[]) {
    int l=0,count=0,c=0,p,d=0;
    while (email[l] != '\0') {
        l=l+1;
    }
    for (int i = 0; i < l; i++) {
        if (email[i] == '@') {
            p=i;
            count=count+1;
        }
        if (email[i] == '.') {
            c=c+1;
        }
        if (isAlphabetic(email[i])==0 && ('9'<email[i]||email[i]<'0')&& email[i]!='@'&& email[i]!='.'&& email[i]!='-' && email[i]!='_') {
            return 0;
        }
    }
    if (l<5||email[l-1]=='@'||email[0]=='@'||count!=1||c==0||email[l-1]=='.'||email[0]=='.'||email[p+1]=='.') {
        return 0;
    }
    for (int i =p;i<l;i++) {
        if (email[i]=='.') {
            d=d+1;
        }
    }
    if (d==0) {
        return 0;
    }
    return 1;
}
int checkLoginFormat(char name[]) {
    int l=0;
    while (name[l]!='\0'&&name[l]!='\n') {
        l=l+1;
    }
    for (int i=0;i<l;i++) {
        if (isAlphabetic(name[i])==0 && (name[i]>'9'||name[i]<'0')&&name[i]!='_'&&name[i]!='-'&&name[i]!='.') {
            return 0;
        }
    }
    return 1;
}
void generateHexKey(int length, char key[]) {
    char hexkey[] = "0123456789ABCDEF";
    for (int i = 0; i < length; i++) {
        int index = rand() % (strlen(hexkey));
        key[i] = hexkey[index];
    }
    key[length] = '\0';
    for (int i=0;i<length;i++) {
        printf("%c", key[i]);
    }
}
float globalSecurityLevel(struct User users[], int n){
    averageScore(users, n);
    if (averageScore(users, n) == 100) {
        printf("Global security level is : perfect");
    }
    if (averageScore(users, n) <100&&averageScore(users, n) >= 80) {
        printf("Global security level is excelent");
    }
    if (averageScore(users, n) <80&&averageScore(users, n) >= 60) {
        printf("Global security level is good");
    }
    if (averageScore(users,n) <60&&averageScore(users, n) >= 40) {
        printf("Global security level is average");
    }
    if (averageScore(users, n) <40&&averageScore(users, n) >= 20) {
        printf("Global security level is poor");
    }
    if (averageScore(users, n) <20&&averageScore(users, n) >= 10) {
        printf("Global security level is  very bad");
    }
    if (averageScore(users, n) <10&&averageScore(users, n) >= 0) {
        printf("Global security level is awful");
    }
}

void showSecurityTips() {
    printf("=== Security Tips ===\n");
    printf("1. Use strong and unique passwords.\n");
    printf("2. Do not share your password with anyone.\n");
    printf("3. Change your passwords regularly.\n");
    printf("4. Enable Two-Factor Authentication (2FA).\n");
    printf("5. Beware of suspicious emails and links.\n");
    printf("6. Always log out from public computers.\n");
    printf("7. Keep your software up to date.\n");
    printf("=====================\n");
}