#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>
#include "Encryption and decryption library.h"
void swap(char *a,char *b) {
    char temp;
    temp = *a;
    *a = *b;
    *b = temp;
}
void inputMessage(struct Message *m) {
    printf("Enter text: ");
    scanf(" %[^\n]200s", m->text);
}
void displayMessage(struct Message *m) {
    printf("Message content: %s\n", (*m).text);
}
int isUppercase(char c) {
    if ((int)c>=65 && (int)c<=90) {
        return 1;
    }
    else {
    return 0;}
}
int isLowercase(char c) {
    if (c>='a'&&c<='z') {
        return 1;
    }
    else {
        return 0;
    }
};
int isAlphabetic(char c) {
    if (c>='a'&&c<='z' || c>='A'&&c<='Z') {
        return 1;
    }
    else {
        return 0;
    }
}
void toUppercase(struct Message *m) {
    (*m).length=strlen((*m).text);
    for (int i = 0; i < (*m).length; i++) {
        if ((*m).text[i]>='a' && (*m).text[i]<='z') {
            (*m).text[i] = (*m).text[i]-32;
        }
    }
}
void toLowercase(struct Message *m) {
    (*m).length=strlen((*m).text);
    for (int i = 0; i < m->length; i++) {
        if ((*m).text[i]>='A' && (*m).text[i]<='Z') {
            (*m).text[i] = (*m).text[i]+32;
        }
    }
}
void reverseMessage(struct Message *m) {
    (*m).length=strlen((*m).text);
    for (int i = 0; i < (*m).length/2; i++) {
        swap(&m->text[i], &m->text[m->length-1-i]);
    }
}
void removeSpaces(struct Message *m) {
    char temp[200];
    int i,j=0;
    (*m).length=strlen((*m).text);
    for ( i = 0; i < (*m).length; i++) {
        if ((*m).text[i] != ' ') {
            temp[j]=(*m).text[i];
            j=j+1;
        }
    }
    for (i=0; i<j;i++) {
        (*m).text[i] = temp[i];
    }
    (*m).text[j] = '\0';
}
void encryptCesar(struct Message *m,int key) {
    (*m).length=strlen((*m).text);
    for (int i = 0; i < (*m).length; i++) {
        if (isAlphabetic((*m).text[i])==1) {
            if (isUppercase((*m).text[i])==1) {
                (*m).text[i] =((*m).text[i]-65 +key)%26 +65;
            }
            else if (isLowercase((*m).text[i])==1) {
                (*m).text[i] = ((*m).text[i]-97 + key)%26 +97;}
        }
    }
}
void decryptCesar(struct Message *m,int key) {
    (*m).length=strlen((*m).text);
    for (int i = 0; i < (*m).length; i++) {
        if (isAlphabetic((*m).text[i])==1) {
            if (isUppercase((*m).text[i])==1) {
                (*m).text[i] =((*m).text[i]-65 -key);
                if ((*m).text[i]<0) {
                    (*m).text[i]=(*m).text[i]+26;
                }
                (*m).text[i]=(*m).text[i]%26 +65;
            }
            else if (isLowercase((*m).text[i])==1) {
                (*m).text[i] = ((*m).text[i]-97 - key);
                if ((*m).text[i]<0) {
                    (*m).text[i]=(*m).text[i]+26;
                }
                (*m).text[i]=(*m).text[i]%26 +97;}
        }
    }
}
void encryptXOR(struct Message *m, int key) {
    int i = 0;
    while (m->text[i] != '\0') {
        if (m->text[i] != '\n') {
            m->text[i] = m->text[i] ^ key;   // XOR only normal chars
        }
        i++;
    }
}
void decryptXOR(struct Message *m, int key) {
    int i = 0;
    while (m->text[i] != '\0') {
        if (m->text[i] != '\n') {
            m->text[i] = m->text[i] ^ key;   // XOR only normal chars
        }
        i++;
    }
}
void encryptSubstitution(struct Message *m,char key[26]) {
    int i;
    (*m).length=strlen((*m).text);
    for (int i = 0; i < (*m).length; i++) {
        if (isAlphabetic((*m).text[i])==1) {
            if (isUppercase((*m).text[i])==1) {
                (*m).text[i] =key[(*m).text[i]-'A'];
                if ((*m).text[i]>='a' && (*m).text[i]<='z') {
                    (*m).text[i] = (*m).text[i]-32;
                }
            }
            else if (isLowercase((*m).text[i])==1) {
                (*m).text[i]=key[(*m).text[i]-'a'];
                if ((*m).text[i]>='A' && (*m).text[i]<='Z') {
                    (*m).text[i] = (*m).text[i]+32;
                }
            }
        }
    }
}
void decryptSubstitution(struct Message *m, char key[26]) {
    // First, convert the key to all uppercase
    char upperKey[26];
    for (int i = 0; i < 26; i++) {
        char c = key[i];
        if (c >= 'a' && c <= 'z') {
            upperKey[i] = c - 32; // convert to uppercase
        } else {
            upperKey[i] = c;
        }
    }

    m->length = strlen(m->text);

    // Now decrypt each character
    for (int i = 0; i < m->length; i++) {
        if (isAlphabetic(m->text[i]) == 1) {
            if (isUppercase(m->text[i]) == 1) {
                // Search the key for the matching letter
                for (int j = 0; j < 26; j++) {
                    if (m->text[i] == upperKey[j]) {
                        m->text[i] = 'A' + j; // restore original uppercase
                        break;
                    }
                }
            }
            else if (isLowercase(m->text[i]) == 1) {
                // Convert message letter to uppercase to search in key
                char temp = m->text[i] - 32;
                for (int j = 0; j < 26; j++) {
                    if (temp == upperKey[j]) {
                        m->text[i] = 'a' + j; // restore original lowercase
                        break;
                    }
                }
            }
        }
    }
}
int isValidKey(char key[26]) {
    int t=1,i,j,l=0;
    while (key[l]!='\0') {
        l=l+1;
    }
    if (l!=26) {
        return 0;
    }
    // First, convert the key to all uppercase
    char upperKey[26];
    for ( i = 0; i < 26; i++) {
        char c = key[i];
        if (c >= 'a' && c <= 'z') {
            upperKey[i] = c - 32; // convert to uppercase
        } else {
            upperKey[i] = c;
        }
    }
    for (int i = 0; i < 26; i++) {
        if (isAlphabetic(upperKey[i])==0) {
            t=0;
        }
    }
        for (int i = 0; i < 26; i++) {
            for (int j = i + 1; j < 26; j++) {
                if (upperKey[i] == upperKey[j]){
                    t=0;
    }
}
        }return t;}
int compareMessages(struct Message *m1, struct Message *m2) {
    int t=1,i,j,l1=0,l2=0;
    while ((*m1).text[l1]!='\0') {
        l1=l1+1;
    }
    while ((*m2).text[l2]!='\0') {
        l2=l2+1;
    }
    if (l1!=l2) {
        return 0;
    }
    if (l1==l2) {
        for (i=0;i<l1;i++) {
            if ((*m1).text[i]!=(*m2).text[i]) {
                return 0;
            }
        }
    }
    return t;
}
int countCharacter(struct Message *m, char c) {
    int count=0;
    (*m).length=strlen((*m).text);
    for (int i = 0; i < (*m).length; i++) {
        if ((*m).text[i]==c) {
            count++;
        }
    }
    return count;
}
void frequencyAnalysis(struct Message *m,int c[26]) {
    int l=0,j,k;
    for (j=0;j<26;j++) {
        c[j]=0;
    }
    (*m).length=strlen((*m).text);
    toUppercase(m);
    for (int i =0; i < (*m).length; i++) {
        if ((*m).text[i]<='Z'&&(*m).text[i]>='A') {c[(*m).text[i]-'A']++;}
    }
}
float coincidenceIndex(struct Message *m) {
    float ic=0;
    int l=0;
    int c=0;
    while ((*m).text[l]!='\0') {
        if (isAlphabetic((*m).text[l])==1) {
            c=c+1;
        }
        l=l+1;
    }
    int freq[26] = {0};
    frequencyAnalysis(m,freq);
    int i;
    for (i=0;i<26;i++) {
        ic = ic+(freq[i]*(freq[i]-1));
    }
    ic = ic/(float)(c*(c-1));
    return ic;
}
