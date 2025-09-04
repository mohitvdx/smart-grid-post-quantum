#include "../third_party/dilithium/ref/api.h"
#include <stdio.h>
#include <string.h>
#include <assert.h>

int main() {
    unsigned char pk[CRYPTO_PUBLICKEYBYTES];
    unsigned char sk[CRYPTO_SECRETKEYBYTES];
    unsigned char sig[CRYPTO_BYTES];
    size_t siglen = 0;
    const char msg[] = "test message for dilithium";
    int ret;

    printf("CRYPTO_PUBLICKEYBYTES=%d, CRYPTO_SECRETKEYBYTES=%d, CRYPTO_BYTES=%d\n", CRYPTO_PUBLICKEYBYTES, CRYPTO_SECRETKEYBYTES, CRYPTO_BYTES);

    ret = crypto_sign_keypair(pk, sk);
    printf("keypair ret=%d\n", ret);
    assert(ret == 0);

    ret = crypto_sign_signature(sig, &siglen, (const unsigned char*)msg, strlen(msg), NULL, 0, sk);
    printf("sign ret=%d, siglen=%zu\n", ret, siglen);
    assert(ret == 0);

    printf("sig (first 32): ");
    for (size_t i = 0; i < 32; ++i) printf("%02x", sig[i]);
    printf("\nsig (last 32): ");
    for (size_t i = (siglen>32?siglen-32:0); i < siglen; ++i) printf("%02x", sig[i]);
    printf("\n");

    ret = crypto_sign_verify_internal(sig, siglen, (const unsigned char*)msg, strlen(msg), NULL, 0, pk);
    printf("verify ret=%d\n", ret);
    assert(ret == 0);

    printf("Minimal Dilithium5 test PASSED.\n");
    return 0;
}
