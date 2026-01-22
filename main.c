#include <ctype.h>
#include <stdio.h>
#include "Encryption and decryption library.h"
#include "Security audit and analysis library.h"
#include <stdlib.h>
#include <time.h>
void encryptionMenu() {
    int choice;
    struct Message m;
    struct Message n;
    char c;
    int k;
    char key[26];
    int counts[26];
    do {
        printf("\n==================================================\n");
        printf("          ENCRYPTION & DECRYPTION\n");
        printf("==================================================\n");
        printf(" 1.  Asks the user to enter a message\n");
        printf(" 2.  Displays the stored message\n");
        printf(" 3.  Checks if a character is uppercase\n");
        printf(" 4.  Checks if a character is lowercase\n");
        printf(" 5.  Checks if a character is alphabetic\n");
        printf(" 6.  Converts message to uppercase\n");
        printf(" 7.  Converts message to lowercase\n");
        printf(" 8.  Reverses the characters in the message\n");
        printf(" 9.  Removes all spaces from the message\n");
        printf(" 10. Encrypts message using Caesar cipher\n");
        printf(" 11. Decrypts message using Caesar cipher\n");
        printf(" 12. Encrypts message using XOR logic\n");
        printf(" 13. Decrypts message using XOR logic\n");
        printf(" 14. Encrypts message using substitution\n");
        printf(" 15. Decrypts message using substitution\n");
        printf(" 16. Validates if the encryption key is secure\n");
        printf(" 17. Compares two different messages\n");
        printf(" 18. Counts occurrences of a specific character\n");
        printf(" 19. Performs frequency analysis on the text\n");
        printf(" 20. Calculates the index of coincidence\n");
        printf(" 0.  Return to System Home\n");
        printf("==================================================\n");
        printf("Choose an operation: ");

        scanf("%d", &choice);

        switch (choice) {
            case 1:  inputMessage(&m); break;
            case 2:  inputMessage(&m);
                displayMessage(&m);
                break;
            case 3:
                printf("Enter a character: ");
                getchar();
                c = getchar();
                if (isUppercase(c)==1) {
                    printf("yes");
                }
                else {
                    printf("no");
                };break;
            case 4:  printf("Enter a character: ");
                getchar();
                c = getchar();
                if (isLowercase(c)==1) {
                    printf("yes");
                }
                else {
                    printf("no");
                };
                break;
            case 5:  printf("Enter a character: ");
                getchar();
                c = getchar();
                if (isAlphabetic(c)==1) {
                    printf("yes");
                }
                else {
                    printf("no");
                };
                break;
            case 6:  inputMessage(&m);
                toUppercase(&m);
                displayMessage(&m);
                break;
            case 7:  inputMessage(&m);
                toLowercase(&m);
                displayMessage(&m);
                break;
            case 8:  inputMessage(&m);
                reverseMessage(&m);
                displayMessage(&m); break;
            case 9:  inputMessage(&m);
                removeSpaces(&m);
                displayMessage(&m); break;
            case 10: inputMessage(&m);
                printf("enter key:");
                scanf("%d",&k);
                encryptCesar(&m,k);
                displayMessage(&m); break;
            case 11: inputMessage(&m);
                printf("enter key:");
                scanf("%d",&k);
                decryptCesar(&m,k);
                displayMessage(&m); break;
            case 12: inputMessage(&m);
                printf("enter key:");
                scanf("%d",&k);
                encryptXOR(&m,k);
                displayMessage(&m); break;
            case 13: inputMessage(&m);
                printf("enter key:");
                scanf("%d",&k);
                decryptXOR(&m,k);
                displayMessage(&m);break;
            case 14: inputMessage(&m);
                printf("enter key:");
                scanf(" %[^\n]200s",key);
                encryptSubstitution(&m,key);
                displayMessage(&m);break;
            case 15: inputMessage(&m);
                printf("enter key:");
                scanf(" %[^\n]200s",key);
                decryptSubstitution(&m,key);
                displayMessage(&m);break;
            case 16:
                printf("Enter text: ");
                scanf(" %[^\n]200s",key);
                if (isValidKey(key)==1) {
                    printf("yes");
                }
                else {
                    printf("no");
                };break;
            case 17: inputMessage(&m);
                inputMessage(&n);
                if (compareMessages(&m,&n)==1) {
                    printf("yes");
                }
                else {
                    printf("no");
                }
                break;
            case 18: inputMessage(&m);
                printf("Enter a character: ");
                getchar();
                c = getchar();
                printf("the count of %c is: %d",c,countCharacter(&m,c));
                break;
            case 19:
                inputMessage(&m);
                frequencyAnalysis(&m,counts);
                for (int i = 0; i < 26; i++) {
                if (counts[i] > 0) {
                    printf("%c: %d\n", i + 'A', counts[i]);
                }
            }; break;
            case 20: inputMessage(&m);
                printf("the  coincidenceIndex is : %f",coincidenceIndex(&m));break;
            case 0:  printf("\nReturning to Main Menu...\n"); break;
            default: printf("\nInvalid choice! Please try again.\n"); break;
        }
    } while (choice != 0);
}
void securityAuditMenu() {
    int choice;
    char myText[200];
    int result;
    int n;
    struct User users[200];
    do {
        printf("\n==================================================\n");
        printf("       SECURITY AUDIT & ANALYSIS MENU      \n");
        printf("==================================================\n");
        printf(" 1.  Count Uppercase Letters \n");
        printf(" 2.  Count Lowercase Letters \n");
        printf(" 3.  Count Digits \n");
        printf(" 4.  Calculate Percentage of Uppercase \n");
        printf(" 5.  Return Text Length \n");
        printf(" 6.  Display General Text Statistics \n");
        printf(" 7.  Check if Password is Very Strong \n");
        printf(" 8.  Generate Random Key \n");
        printf(" 9.  Verify hexadecimal format \n");
        printf(" 10. Generate Random Password \n");
        printf(" 11. Return Password Strength Score \n");
        printf(" 12. Compute Average Security Score \n");
        printf(" 13. Display Global Security Report \n");
        printf(" 14. Count Users with Strong Passwords \n");
        printf(" 15. Show General Security Advice \n");
        printf(" 16. Verify Email Format \n");
        printf(" 17. Verify Login Validity \n");
        printf(" 18. Generate Hexadecimal Key \n");
        printf(" 19. Display Top 3 Passwords \n");
        printf(" 20. Compute Global Security Level \n");
        printf(" 0.  Back to Main Menu \n");
        printf("==================================================\n");
        printf("Enter Choice (1-20): ");

        scanf("%d", &choice);
        while(getchar() != '\n'); // Buffer clear

        switch(choice) {
            case 1:printf("Enter a string to analyze: ");
                if (scanf(" %[^\n]", myText) == 1) {
                    result = countUppercase(myText);
                    printf("\nAnalysis Results:\n");
                    printf("Text provided: %s\n", myText);
                    printf("Number of uppercase letters found: %d\n", result);
                }
         break;
            case 2: printf("Enter a string to analyze: ");
                if (scanf(" %[^\n]", myText) == 1) {
                    result = countLowercase(myText);
                    printf("\nAnalysis Results:\n");
                    printf("Text provided: %s\n", myText);
                    printf("Number of lowercase letters found: %d\n", result);
                } break;
            case 3: printf("Enter a string to analyze: ");
                if (scanf(" %[^\n]", myText) == 1) {
                    result = countDigits(myText);
                    printf("\nAnalysis Results:\n");
                    printf("Text provided: %s\n", myText);
                    printf("Number of digits found: %d\n", result);
                } break;
            case 4: printf("Enter a string to analyze: ");
                if (scanf(" %[^\n]", myText) == 1) {
                    result = percentUppercase(myText);
                    printf("\nAnalysis Results:\n");
                    printf("Text provided: %s\n", myText);
                    printf("Percentage of uppercase letters: %d\n", result);
                } break;
            case 5: printf("Enter a string to analyze: ");
                if (scanf(" %[^\n]", myText) == 1) {
                    result = textLength(myText);
                    printf("\nAnalysis Results:\n");
                    printf("Text provided: %s\n", myText);
                    printf("Text length: %d\n", result);
                }break;
            case 6: printf("Enter a string to analyze: ");
                if (scanf(" %[^\n]", myText) == 1) {
                    displayTextStats(myText);
                } break;
            case 7: printf("Enter a password to analyze: ");
                if (scanf(" %[^\n]", myText) == 1) {
                    result = veryStrongPassword(myText);
                    if (result==1){printf("yes");}
                    if (result==0){printf("no");}}break;
            case 8: printf("enter the length of key: ");
                scanf("%d",&n);
                generateKey(n, myText);
                break;
            case 9: printf("Enter a Key to analyze: ");
                if (scanf(" %[^\n]", myText) == 1) {
                    result =isHexKey(myText);
                    if (result==1) { printf("Key provided:'%s' is valid", myText);}
                    else {
                        printf("Key provided:'%s' is not valid", myText);
                    }
                };break;
            case 10: printf("enter the length of password: ");
                scanf("%d",&n);
                generateRandomPassword(n, myText); break;
            case 11: printf("Enter a password to analyze: ");
                if (scanf(" %[^\n]", myText) == 1) {
                    result = passwordScore(myText);
                    printf("\nAnalysis Results:\n");
                    printf("Password provided: %s\n", myText);
                    printf("Password score: %d\n", result);
                }break;
            case 12:
                struct User database[100];
                n = 0; // Number of currently active users
                printf("How many users do you want to add? ");
                scanf("%d", &n);
                // 3. Loop to initialize each user
                for (int i = 0; i < n; i++) {
                    printf("\n--- Initializing User %d ---\n", i + 1);
                    printf("Name: ");
                    scanf("%s", database[i].name);
                    printf("Password: ");
                    scanf("%s", database[i].password);

                    // Setting default values
                    database[i].role = 0;  // Default: User
                    database[i].state = 0; // Default: Active
                }
                result =averageScore(database, n);
                printf("\nAnalysis Results:\n");
                printf("Average score: %d\n", result);break;
            case 13:
                printf("enter number of users: ");
                scanf("%d",&n);
                for (int i = 0; i < n; i++) {
                    printf("\n--- Registering User %d ---\n", i + 1);

                    printf("Enter Name: ");
                    scanf(" %19s", users[i].name); // Limit to 19 chars to prevent overflow

                    printf("Enter Password: ");
                    scanf(" %19s", users[i].password);

                    printf("Enter Role (1 for Admin, 0 for User): ");
                    scanf("%d", &users[i].role);

                    printf("Enter State (0 for Active, 1 for Blocked): ");
                    scanf("%d", &users[i].state);

                    printf("User %s added successfully!\n", users[i].name);
                }
                displaySecurityReport(users,n);
                break;
            case 14:
                n = 0; // Number of currently active users
                printf("How many users do you want to add? ");
                scanf("%d", &n);
                // 3. Loop to initialize each user
                for (int i = 0; i < n; i++) {
                    printf("\n--- Initializing User %d ---\n", i + 1);
                    printf("Name: ");
                    scanf("%s", database[i].name);
                    printf("Password: ");
                    scanf("%s", database[i].password);

                    // Setting default values
                    database[i].role = 0;  // Default: User
                    database[i].state = 0; // Default: Active
                }
                result =countStrongUsers(database, n);
                printf("\nAnalysis Results:\n");
                printf("Number of strong users: %d\n", result);break;
            case 15: showSecurityTips();break;
            case 16: printf("Enter an Email to analyze: ");
                if (scanf(" %[^\n]", myText) == 1) {
                    result =checkEmailFormat(myText);
                    if (result==1) { printf("Email provided:'%s' is valid", myText);}
                    else {
                        printf("Email provided:'%s' is not valid", myText);
                    }
                }  break;
            case 17: printf("Enter a Username to analyze: ");
                if (scanf(" %[^\n]", myText) == 1) {
                    result =checkLoginFormat(myText);
                    if (result==1) { printf("Username provided:'%s' is valid", myText);}
                    else {
                        printf("Username provided:'%s' is not valid", myText);
                    }
                } break;
            case 18:  printf("Enter the length of key: ");
                scanf("%d",&n);
                generateHexKey(n, myText); break;
            case 19: printf("How many users do you want to add? ");
                scanf("%d", &n);
                // 3. Loop to initialize each user
                for (int i = 0; i < n; i++) {
                    printf("\n--- Initializing User %d ---\n", i + 1);
                    printf("Name: ");
                    scanf("%s", database[i].name);
                    printf("Password: ");
                    scanf("%s", database[i].password);

                    // Setting default values
                    database[i].role = 0;  // Default: User
                    database[i].state = 0; // Default: Active
                }
                top3Passwords(database,n); break;
            case 20: printf("How many users do you want to add? ");
                scanf("%d", &n);
                //  Loop to initialize each user
                for (int i = 0; i < n; i++) {
                    printf("\n--- Initializing User %d ---\n", i + 1);
                    printf("Name: ");
                    scanf("%s", database[i].name);
                    printf("Password: ");
                    scanf("%s", database[i].password);

                    // Setting default values
                    database[i].role = 0;  // Default: User
                    database[i].state = 0; // Default: Active
                }
               globalSecurityLevel(database,n);break;
            case 0:  printf("Exiting Audit Library...\n"); break;
            default: printf("Invalid option.\n");
        }
    } while (choice != 0);
}
int main() {
    encryptionMenu();
}