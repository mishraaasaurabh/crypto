#include <stdio.h>
#include <string.h>
#include <openssl/evp.h>
#include <openssl/provider.h>

void print_hex(unsigned char *data, int len) {
    for (int i = 0; i < len; i++)
        printf("%02X ", data[i]);
    printf("\n");
}

int main() {
    // Load legacy provider for DES support (OpenSSL 3.x)
    OSSL_PROVIDER_load(NULL, "legacy");
    OSSL_PROVIDER_load(NULL, "default");

    unsigned char key[8] = {1,2,3,4,5,6,7,8}; // DES uses 8-byte keys

    char input[1024];
    printf("Enter message to encrypt: ");
    fgets(input, sizeof(input), stdin);

    // remove newline
    input[strcspn(input, "\n")] = 0;

    int input_len = strlen(input);

    unsigned char ciphertext[2048];
    unsigned char decrypted[2048];
    int len1, len2, cipher_len, dec_len;

    EVP_CIPHER_CTX *ctx = EVP_CIPHER_CTX_new();

    // ------------------- ENCRYPT -------------------
    EVP_EncryptInit_ex(ctx, EVP_des_ecb(), NULL, key, NULL);
    EVP_CIPHER_CTX_set_padding(ctx, 1); // enable PKCS padding

    EVP_EncryptUpdate(ctx, ciphertext, &len1, (unsigned char*)input, input_len);
    EVP_EncryptFinal_ex(ctx, ciphertext + len1, &len2);

    cipher_len = len1 + len2;

    printf("\nCiphertext (hex): ");
    print_hex(ciphertext, cipher_len);

    // ------------------- DECRYPT -------------------
    EVP_CIPHER_CTX_reset(ctx);

    EVP_DecryptInit_ex(ctx, EVP_des_ecb(), NULL, key, NULL);
    EVP_CIPHER_CTX_set_padding(ctx, 1);

    EVP_DecryptUpdate(ctx, decrypted, &len1, ciphertext, cipher_len);
    EVP_DecryptFinal_ex(ctx, decrypted + len1, &len2);

    dec_len = len1 + len2;
    decrypted[dec_len] = '\0';

    printf("Decrypted text: %s\n", decrypted);

    EVP_CIPHER_CTX_free(ctx);
    return 0;
}
