#include <stdio.h>
#include <string.h>
#include <openssl/evp.h>
#include <openssl/pem.h>

void print_hex(unsigned char *buf, size_t len) {
    for (size_t i = 0; i < len; i++)
        printf("%02X ", buf[i]);
    printf("\n");
}

int main() {
    EVP_PKEY_CTX *ctx;
    EVP_PKEY *params = NULL;

    // -------------------- LOAD BUILT-IN DH PARAMETERS --------------------
    // Use well-known 2048-bit MODP group from RFC 3526
    ctx = EVP_PKEY_CTX_new_id(EVP_PKEY_DH, NULL);
    EVP_PKEY_paramgen_init(ctx);
    EVP_PKEY_CTX_set_dh_paramgen_prime_len(ctx, 2048);  // safe key size
    EVP_PKEY_paramgen(ctx, &params);

    printf("DH parameters loaded.\n");

    // -------------------- Generate Alice's keypair --------------------
    EVP_PKEY_CTX *alice_ctx = EVP_PKEY_CTX_new(params, NULL);
    EVP_PKEY *alice_key = NULL;

    EVP_PKEY_keygen_init(alice_ctx);
    EVP_PKEY_keygen(alice_ctx, &alice_key);

    printf("Alice keypair generated.\n");

    // -------------------- Generate Bob's keypair --------------------
    EVP_PKEY_CTX *bob_ctx = EVP_PKEY_CTX_new(params, NULL);
    EVP_PKEY *bob_key = NULL;

    EVP_PKEY_keygen_init(bob_ctx);
    EVP_PKEY_keygen(bob_ctx, &bob_key);

    printf("Bob keypair generated.\n");

    // -------------------- Compute Shared Secret (Alice) --------------------
    unsigned char secret_a[256];
    size_t secret_a_len = sizeof(secret_a);

    EVP_PKEY_CTX *derive_a = EVP_PKEY_CTX_new(alice_key, NULL);
    EVP_PKEY_derive_init(derive_a);
    EVP_PKEY_derive_set_peer(derive_a, bob_key);
    EVP_PKEY_derive(derive_a, secret_a, &secret_a_len);

    printf("\nAlice shared secret (%zu bytes):\n", secret_a_len);
    print_hex(secret_a, secret_a_len);

    // -------------------- Compute Shared Secret (Bob) --------------------
    unsigned char secret_b[256];
    size_t secret_b_len = sizeof(secret_b);

    EVP_PKEY_CTX *derive_b = EVP_PKEY_CTX_new(bob_key, NULL);
    EVP_PKEY_derive_init(derive_b);
    EVP_PKEY_derive_set_peer(derive_b, alice_key);
    EVP_PKEY_derive(derive_b, secret_b, &secret_b_len);

    printf("Bob shared secret (%zu bytes):\n", secret_b_len);
    print_hex(secret_b, secret_b_len);

    // -------------------- Verify --------------------
    if (secret_a_len == secret_b_len &&
        memcmp(secret_a, secret_b, secret_a_len) == 0) {
        printf("\nSUCCESS: Shared secrets match!\n");
    } else {
        printf("\nERROR: Shared secrets do NOT match!\n");
    }

    // Cleanup
    EVP_PKEY_free(params);
    EVP_PKEY_free(alice_key);
    EVP_PKEY_free(bob_key);
    EVP_PKEY_CTX_free(ctx);
    EVP_PKEY_CTX_free(alice_ctx);
    EVP_PKEY_CTX_free(bob_ctx);
    EVP_PKEY_CTX_free(derive_a);
    EVP_PKEY_CTX_free(derive_b);

    return 0;
}
