#include <stdio.h>
#include <string.h>
#include <openssl/evp.h>
#include <openssl/pem.h>

void print_hex(unsigned char *data, int len) {
    for (int i = 0; i < len; i++)
        printf("%02X ", data[i]);
    printf("\n");
}

int main() {
    // -------------------- GENERATE RSA KEYPAIR --------------------
    EVP_PKEY_CTX *kctx = EVP_PKEY_CTX_new_id(EVP_PKEY_RSA, NULL);
    EVP_PKEY *keypair = NULL;

    if (!kctx) { printf("Error creating context\n"); return 1; }
    if (EVP_PKEY_keygen_init(kctx) <= 0) return 1;
    if (EVP_PKEY_CTX_set_rsa_keygen_bits(kctx, 2048) <= 0) return 1;
    if (EVP_PKEY_keygen(kctx, &keypair) <= 0) return 1;

    printf("RSA 2048-bit keypair generated.\n");

    // -------------------- INPUT MESSAGE --------------------
    char message[256];
    printf("\nEnter message to encrypt: ");
    fgets(message, sizeof(message), stdin);
    message[strcspn(message, "\n")] = 0;

    int msg_len = strlen(message);

    unsigned char encrypted[256];
    unsigned char decrypted[256];
    size_t encrypted_len, decrypted_len;

    // -------------------- ENCRYPT USING PUBLIC KEY --------------------
    EVP_PKEY_CTX *enc_ctx = EVP_PKEY_CTX_new(keypair, NULL);
    EVP_PKEY_encrypt_init(enc_ctx);

    // RSA_PKCS1 padding (standard)
    EVP_PKEY_CTX_set_rsa_padding(enc_ctx, RSA_PKCS1_PADDING);

    // Determine required buffer size
    EVP_PKEY_encrypt(enc_ctx, NULL, &encrypted_len, (unsigned char*)message, msg_len);

    // Perform encryption
    EVP_PKEY_encrypt(enc_ctx, encrypted, &encrypted_len, (unsigned char*)message, msg_len);

    printf("\nEncrypted (hex): ");
    print_hex(encrypted, encrypted_len);

    // -------------------- DECRYPT USING PRIVATE KEY --------------------
    EVP_PKEY_CTX *dec_ctx = EVP_PKEY_CTX_new(keypair, NULL);
    EVP_PKEY_decrypt_init(dec_ctx);
    EVP_PKEY_CTX_set_rsa_padding(dec_ctx, RSA_PKCS1_PADDING);

    EVP_PKEY_decrypt(dec_ctx, NULL, &decrypted_len, encrypted, encrypted_len);
    EVP_PKEY_decrypt(dec_ctx, decrypted, &decrypted_len, encrypted, encrypted_len);

    decrypted[decrypted_len] = '\0';

    printf("Decrypted message: %s\n", decrypted);

    // Cleanup
    EVP_PKEY_free(keypair);
    EVP_PKEY_CTX_free(kctx);
    EVP_PKEY_CTX_free(enc_ctx);
    EVP_PKEY_CTX_free(dec_ctx);

    return 0;
}
