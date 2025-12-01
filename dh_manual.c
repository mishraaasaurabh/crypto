#include <stdio.h>
#include <stdlib.h>

// safe modular exponentiation
long long power(long long base, long long exp, long long mod) {
    long long result = 1;
    base %= mod;

    while (exp > 0) {
        if (exp & 1)
            result = (result * base) % mod;
        exp >>= 1;
        base = (base * base) % mod;
    }
    return result;
}

// Function to safely read a long long integer
long long readLong(const char *msg) {
    long long x;
    int status;

    while (1) {
        printf("%s", msg);
        status = scanf("%lld", &x);

        if (status == 1) {
            // valid input
            return x;
        }

        // invalid input -> clear buffer
        printf("Invalid input! Please enter a number.\n");
        while (getchar() != '\n');  // flush input buffer
    }
}

int main() {
    long long p = readLong("Enter prime number p: ");
    long long g = readLong("Enter primitive root g: ");
    long long a = readLong("Enter Alice's private key a: ");
    long long b = readLong("Enter Bob's private key b: ");

    long long A = power(g, a, p);
    long long B = power(g, b, p);

    printf("\nAlice's Public Key (A) = %lld\n", A);
    printf("Bob's Public Key   (B) = %lld\n", B);

    long long secret1 = power(B, a, p);
    long long secret2 = power(A, b, p);

    printf("\nAlice's Shared Secret = %lld\n", secret1);
    printf("Bob's Shared Secret   = %lld\n", secret2);

    if (secret1 == secret2)
        printf("\nSUCCESS: Shared secrets match!\n");
    else
        printf("\nERROR: Shared secrets do NOT match!\n");

    return 0;
}
