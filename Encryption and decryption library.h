#ifndef PROJECTALSDS1_ENCRYPTION_AND_DECRYPTION_LIBRARY_H
#define PROJECTALSDS1_ENCRYPTION_AND_DECRYPTION_LIBRARY_H
struct Message {
    char text[200];
    int length;
};
void inputMessage(struct Message *m);
void displayMessage(struct Message *m);
int isUppercase(char c);
int isLowercase(char c);
int isAlphabetic(char c);
void toUppercase(struct Message *m);
void toLowercase(struct Message *m);
void reverseMessage(struct Message *m);
void removeSpaces(struct Message *m);
void encryptCesar(struct Message *m, int key);
void decryptCesar(struct Message *m, int key);
void encryptXOR(struct Message *m, int key);
void decryptXOR(struct Message *m, int key);
void encryptSubstitution(struct Message *m, char key[26]);
void decryptSubstitution(struct Message *m, char key[26]);
int isValidKey(char key[26]);
int compareMessages(struct Message *m1, struct Message *m2);
int countCharacter(struct Message *m, char c);
void frequencyAnalysis(struct Message *m,int c[26]);
float coincidenceIndex(struct Message *m);
#endif //PROJECTALSDS1_ENCRYPTION_AND_DECRYPTION_LIBRARY_H