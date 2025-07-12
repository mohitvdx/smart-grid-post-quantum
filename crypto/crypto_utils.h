#ifndef CRYPTO_UTILS_H
#define CRYPTO_UTILS_H

/**
 * @file crypto_utils.h
 * @brief Cryptographic utility functions simulating hybrid homomorphic-RSA cryptosystem.
 * 
 * This module simulates an integration of:
 *   - RSA digital signatures (2048-bit)
 *   - BFV homomorphic encryption (Brakerski/Fan-Vercauteren scheme)
 * 
 * Mathematical Foundation (BFV):
 *   Ciphertext space: R_q = Z_q[X]/(X^N + 1)
 *   Plaintext space: R_t = Z_t[X]/(X^N + 1)
 *   Operations: Enc(m) = c ∈ R_q; Dec(c) ≈ m mod t
 */

// Simulated BFV ciphertext object (512-byte hex blob)
typedef struct { char data[512]; } BFVCiphertext;

// Simulated RSA-2048 signature object (256-byte)
typedef struct { char data[256]; } RsaSignature;

// --- Key Generation ---

/**
 * @brief Generate RSA keypair (2048-bit). 
 * @param[out] public_key  Hex string representing the public key (512 bits)
 * @param[out] private_key Hex string representing the private key (1024 bits)
 */
void generate_rsa_keys(char* public_key, char* private_key);

/**
 * @brief Generate BFV keypair. These are simulated high-entropy hex blobs.
 * @param[out] public_key  Hex-encoded BFV public key (2048-bit equivalent)
 * @param[out] private_key Hex-encoded BFV secret key (4096-bit equivalent)
 */
void generate_bfv_keys(char* public_key, char* private_key);

// --- BFV Homomorphic Encryption ---

/**
 * @brief Encrypt integer data using simulated BFV scheme.
 * @param power_data The plaintext integer to encrypt.
 * @param public_key The simulated BFV public key.
 * @return Encrypted BFVCiphertext blob.
 */
BFVCiphertext encrypt_bfv(int power_data, const char* public_key);

/**
 * @brief Decrypt ciphertext using simulated BFV private key.
 * @param encrypted_data The ciphertext blob.
 * @param private_key The BFV private key.
 * @return An integer approximating the decrypted plaintext.
 */
int decrypt_bfv(BFVCiphertext encrypted_data, const char* private_key);

// --- RSA Digital Signatures ---

/**
 * @brief Generate an RSA-2048 digital signature over given data.
 * @param data Plaintext to sign.
 * @param private_key The RSA private key.
 * @return Signature blob.
 */
RsaSignature generate_signature(const char* data, const char* private_key);

/**
 * @brief Verify RSA signature.
 * @param data Original plaintext.
 * @param signature Signature blob.
 * @param public_key RSA public key.
 * @return 1 if valid, 0 otherwise.
 */
int verify_signature(const char* data, RsaSignature signature, const char* public_key);

#endif // CRYPTO_UTILS_H
