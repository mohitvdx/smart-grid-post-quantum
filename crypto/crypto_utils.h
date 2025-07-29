#ifndef CRYPTO_UTILS_H
#define CRYPTO_UTILS_H

/**
 * @file crypto_utils.h
 * @brief Cryptographic utility functions simulating hybrid homomorphic-RSA cryptosystem.
 * 
 * This module simulates an integration of:
 *   - BFV homomorphic encryption (Brakerski/Fan-Vercauteren scheme)
 * 
 * Mathematical Foundation (BFV):
 *   Ciphertext space: R_q = Z_q[X]/(X^N + 1)
 *   Plaintext space: R_t = Z_t[X]/(X^N + 1)
 *   Operations: Enc(m) = c ∈ R_q; Dec(c) ≈ m mod t
 */

// Opaque BFV ciphertext object for C++ compatibility
#include "../third_party/bfv_minimal.h"
// Now BFVCiphertext is typedef'd in bfv_minimal.h as an opaque struct pointer.

// --- BFV Key Generation ---

/**
 * @brief Generate BFV keypair. These are simulated high-entropy hex blobs.
 * @param[out] public_key  Hex-encoded BFV public key (2048-bit equivalent)
 * @param[out] private_key Hex-encoded BFV secret key (4096-bit equivalent)
 */
#define BFV_POLY_DEGREE 4096
#define BFV_POLY_HEXLEN (BFV_POLY_DEGREE * 16)
#define BFV_PUBKEY_BUFSIZE (2 * BFV_POLY_HEXLEN + 1)
#define BFV_PRIVKEY_BUFSIZE (BFV_POLY_HEXLEN + 1)

// public_key: hex string, must be at least BFV_PUBKEY_BUFSIZE bytes
// private_key: hex string, must be at least BFV_PRIVKEY_BUFSIZE bytes
void generate_bfv_keys(char* public_key, char* private_key);
BFVCiphertext* encrypt_bfv(int power_data, const char* public_key);
int decrypt_bfv(BFVCiphertext* encrypted_data, const char* private_key);

// --- RSA Digital Signatures ---

/**
 * @brief Generate an RSA-2048 digital signature over given data.
 * @param data Plaintext to sign.
 * @param private_key The RSA private key.
 * @return Signature blob.
 */
#endif // CRYPTO_UTILS_H
