#ifndef BFV_MINIMAL_H
#define BFV_MINIMAL_H

#ifdef __cplusplus
extern "C"
{
#endif

#include <stddef.h>

    typedef struct BFVCiphertext BFVCiphertext;
    // public_key: hex string, must be at least (N*16*2+1) bytes; private_key: hex string, at least (N*16+1) bytes
    void bfv_generate_keys(char *public_key, char *private_key, size_t N);
    // public_key: hex string as above
    BFVCiphertext *bfv_encrypt(int plaintext, const char *public_key, size_t N);
    // private_key: hex string as above
    int bfv_decrypt(const BFVCiphertext *ciphertext, const char *private_key, size_t N);
    BFVCiphertext *bfv_add(const BFVCiphertext *ct1, const BFVCiphertext *ct2);
    BFVCiphertext *bfv_deepcopy_ciphertext(const BFVCiphertext *ciphertext);
    void bfv_free_ciphertext(BFVCiphertext *ciphertext);
    void bfv_serialize_ciphertext(const BFVCiphertext *ct, char *out, size_t N);

#ifdef __cplusplus
}
#endif

#endif // BFV_MINIMAL_H
