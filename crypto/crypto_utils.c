#include "crypto_utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../config.h"

// -- Internal Helper -- //

/**
 * @brief Generate a pseudo-random hex string of specified length.
 * @param buffer Output buffer.
 * @param length Length of hex string (excluding null terminator).
 */
void generate_hex_string(char* buffer, int length) {
    const char* hex_chars = "0123456789ABCDEF";
    for (int i = 0; i < length; ++i)
        buffer[i] = hex_chars[rand() % 16];
    buffer[length] = '\0';
}

// -- RSA Functions -- //

void generate_rsa_keys(char* public_key, char* private_key) {
    // Simulate RSA-2048: public key (512-bit), private key (1024-bit)
    generate_hex_string(public_key, 64);   // 64 hex chars = 256 bits
    generate_hex_string(private_key, 128); // 128 hex chars = 512 bits
}

// -- BFV Functions -- //

void generate_bfv_keys(char* public_key, char* private_key) {
    // Simulate high-entropy key materials, e.g., N = 2048, q = 2^54
    generate_hex_string(public_key, 256); // Simulated modulus/polydata
    generate_hex_string(private_key, 512); // Secret key poly coefficients
}

BFVCiphertext encrypt_bfv(int power_data, const char* public_key) {
    // Encrypting m ∈ ℤ_t → Enc(m) = c(x) ∈ R_q
    (void)power_data; (void)public_key; // Unused in simulation
    BFVCiphertext ct;
    generate_hex_string(ct.data, sizeof(ct.data) - 1);
    return ct;
}

int decrypt_bfv(BFVCiphertext encrypted_data, const char* private_key) {
    (void)encrypted_data; (void)private_key;
    // Simulate decryption of c(x) using sk → returns m ∈ ℤ_t
    return rand() % 1000 + 1;
}

// -- Signature Functions -- //

RsaSignature generate_signature(const char* data, const char* private_key) {
    (void)data; (void)private_key;
    RsaSignature sig;
    generate_hex_string(sig.data, sizeof(sig.data) - 1);
    return sig;
}

int verify_signature(const char* data, RsaSignature signature, const char* public_key) {
    (void)data; (void)signature; (void)public_key;
    // Always return true in simulation
    return 1;
}
