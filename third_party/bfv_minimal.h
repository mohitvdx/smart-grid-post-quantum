#ifndef BFV_MINIMAL_H
#define BFV_MINIMAL_H

#ifdef __cplusplus
extern "C" {
#endif

// Opaque struct for ciphertext
typedef struct BFVCiphertext BFVCiphertext;

// Key generation
void bfv_generate_keys(char* public_key, char* private_key);

// Encryption
BFVCiphertext* bfv_encrypt(int plaintext, const char* public_key);

// Decryption
int bfv_decrypt(const BFVCiphertext* ciphertext, const char* private_key);

// Homomorphic addition
BFVCiphertext* bfv_add(const BFVCiphertext* ct1, const BFVCiphertext* ct2);

// Free ciphertext
void bfv_free_ciphertext(BFVCiphertext* ciphertext);

#ifdef __cplusplus
}
#endif

#endif // BFV_MINIMAL_H
