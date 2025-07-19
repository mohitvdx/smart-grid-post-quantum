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
void generate_bfv_keys(char* public_key, char* private_key);

// --- BFV Homomorphic Encryption ---

/**
 * @brief Encrypt integer data using real BFV scheme.
 * @param power_data The plaintext integer to encrypt.
 * @param public_key The BFV public key.
 * @return Encrypted BFVCiphertext pointer.
 */
BFVCiphertext* encrypt_bfv(int power_data, const char* public_key);

/**
 * @brief Decrypt ciphertext using BFV private key.
 * @param encrypted_data The ciphertext pointer.
 * @param private_key The BFV private key.
 * @return The decrypted integer.
 */
int decrypt_bfv(BFVCiphertext* encrypted_data, const char* private_key);

// --- RSA Digital Signatures ---

/**
 * @brief Generate an RSA-2048 digital signature over given data.
 * @param data Plaintext to sign.
 * @param private_key The RSA private key.
 * @return Signature blob.
 */
#endif // CRYPTO_UTILS_H
