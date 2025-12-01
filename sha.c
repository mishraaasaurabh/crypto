#include <stdio.h>
#include <string.h>
#include <openssl/sha.h>

void print_hex(unsigned char *hash, int len) {
    for (int i = 0; i < len; i++)
        printf("%02x", hash[i]);
    printf("\n");
}

int main() {
    char input[1024];
    unsigned char hash[SHA_DIGEST_LENGTH];

    printf("Enter string: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0; // remove newline

    // Compute SHA-1
    SHA1((unsigned char*)input, strlen(input), hash);

    printf("SHA-1 digest: ");
    print_hex(hash, SHA_DIGEST_LENGTH);

    return 0;
}
