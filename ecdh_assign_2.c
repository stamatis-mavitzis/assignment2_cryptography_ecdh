#include <sodium.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <getopt.h>

void print_help() {
    printf("Usage: ./ecdh_assign2 -o output.txt [-a alice_priv_hex] [-b bob_priv_hex] [-c context]\n");
    printf("Options:\n");
    printf("  -o path      Path to output file (required)\n");
    printf("  -a number    Alice's private key (hexadecimal, optional)\n");
    printf("  -b number    Bob's private key (hexadecimal, optional)\n");
    printf("  -c context   Context string for key derivation (default: \"ECDH_KDF\")\n");
    printf("  -h           Show this help message\n");
}

void print_hex(FILE *f, const char *label, const unsigned char *data, size_t len) {
    fprintf(f, "%s\n", label);
    for (size_t i = 0; i < len; i++)
        fprintf(f, "%02x", data[i]);
    fprintf(f, "\n\n");
}

int main(int argc, char *argv[]) {
    if (sodium_init() < 0) {
        fprintf(stderr, "libsodium initialization failed\n");
        return 1;
    }

    char *output_path = NULL;
    char *alice_hex = NULL;
    char *bob_hex = NULL;
    char *context_str = "ECDH_KDF";

    int opt;
    while ((opt = getopt(argc, argv, "o:a:b:c:h")) != -1) {
        switch (opt) {
            case 'o': output_path = optarg; break;
            case 'a': alice_hex = optarg; break;
            case 'b': bob_hex = optarg; break;
            case 'c': context_str = optarg; break;
            case 'h': print_help(); return 0;
            default: print_help(); return 1;
        }
    }

    if (!output_path) {
        fprintf(stderr, "Error: output file (-o) is required.\n");
        print_help();
        return 1;
    }

    unsigned char alice_sk[crypto_scalarmult_SCALARBYTES];
    unsigned char bob_sk[crypto_scalarmult_SCALARBYTES];
    unsigned char alice_pk[crypto_scalarmult_BYTES];
    unsigned char bob_pk[crypto_scalarmult_BYTES];
    unsigned char shared_alice[crypto_scalarmult_BYTES];
    unsigned char shared_bob[crypto_scalarmult_BYTES];
    unsigned char key_enc_a[32], key_mac_a[32];
    unsigned char key_enc_b[32], key_mac_b[32];

    // --- Generate or import Alice's private key ---
    if (alice_hex) {
        if (strncmp(alice_hex, "0x", 2) == 0) alice_hex += 2;
        if (sodium_hex2bin(alice_sk, sizeof(alice_sk), alice_hex,
                           strlen(alice_hex), NULL, NULL, NULL) != 0) {
            fprintf(stderr, "Invalid hex for Alice's private key\n");
            return 1;
        }
    } else {
        randombytes_buf(alice_sk, sizeof(alice_sk));
    }

    // --- Generate or import Bob's private key ---
    if (bob_hex) {
        if (strncmp(bob_hex, "0x", 2) == 0) bob_hex += 2;
        if (sodium_hex2bin(bob_sk, sizeof(bob_sk), bob_hex,
                           strlen(bob_hex), NULL, NULL, NULL) != 0) {
            fprintf(stderr, "Invalid hex for Bob's private key\n");
            return 1;
        }
    } else {
        randombytes_buf(bob_sk, sizeof(bob_sk));
    }

    // --- Compute public keys ---
    crypto_scalarmult_base(alice_pk, alice_sk);
    crypto_scalarmult_base(bob_pk, bob_sk);

    // --- Compute shared secrets (with error checking) ---
    if (crypto_scalarmult(shared_alice, alice_sk, bob_pk) != 0) {
        fprintf(stderr, "Error computing Alice's shared secret\n");
        return 1;
    }
    if (crypto_scalarmult(shared_bob, bob_sk, alice_pk) != 0) {
        fprintf(stderr, "Error computing Bob's shared secret\n");
        return 1;
    }

    // --- Derive keys (two for each side) ---
    crypto_kdf_derive_from_key(key_enc_a, 32, 1, context_str, shared_alice);
    crypto_kdf_derive_from_key(key_mac_a, 32, 2, context_str, shared_alice);
    crypto_kdf_derive_from_key(key_enc_b, 32, 1, context_str, shared_bob);
    crypto_kdf_derive_from_key(key_mac_b, 32, 2, context_str, shared_bob);

    // --- Write results to output file ---
    FILE *out = fopen(output_path, "w");
    if (!out) {
        perror("fopen");
        return 1;
    }

    print_hex(out, "Alice's Public Key:", alice_pk, sizeof(alice_pk));
    print_hex(out, "Bob's Public Key:", bob_pk, sizeof(bob_pk));
    print_hex(out, "Shared Secret (Alice):", shared_alice, sizeof(shared_alice));
    print_hex(out, "Shared Secret (Bob):", shared_bob, sizeof(shared_bob));

    if (memcmp(shared_alice, shared_bob, sizeof(shared_alice)) == 0)
        fprintf(out, "Shared secrets match!\n\n");
    else
        fprintf(out, "Shared secrets do NOT match!\n\n");

    print_hex(out, "Derived Encryption Key (Alice):", key_enc_a, 32);
    print_hex(out, "Derived Encryption Key (Bob):", key_enc_b, 32);
    if (memcmp(key_enc_a, key_enc_b, 32) == 0)
        fprintf(out, "Encryption keys match!\n\n");
    else
        fprintf(out, "Encryption keys do NOT match!\n\n");

    print_hex(out, "Derived MAC Key (Alice):", key_mac_a, 32);
    print_hex(out, "Derived MAC Key (Bob):", key_mac_b, 32);
    if (memcmp(key_mac_a, key_mac_b, 32) == 0)
        fprintf(out, "MAC keys match!\n\n");
    else
        fprintf(out, "MAC keys do NOT match!\n\n");

    fclose(out);
    printf("Results written to %s\n", output_path);
    return 0;
}
