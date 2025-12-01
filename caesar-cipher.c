#include <stdio.h>
#include <string.h>
#include <ctype.h>

void encrypt(char text[], int key) {
    for (int i = 0; text[i]; i++) {
        if (isalpha(text[i])) {
            char base = isupper(text[i]) ? 'A' : 'a';
            text[i] = (text[i] - base + key) % 26 + base;
        }
    }
}

void decrypt(char text[], int key) {
    encrypt(text, 26 - key);
}

int main() {
    char msg[100];
    int key;

    printf("Enter message: ");
    fgets(msg, sizeof(msg), stdin);

    printf("Enter key: ");
    scanf("%d", &key);
    key=key%26;

    encrypt(msg, key);
    printf("Encrypted: %s\n", msg);

    decrypt(msg, key);
    printf("Decrypted: %s\n", msg);

    return 0;
}
