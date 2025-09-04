#include "../third_party/dilithium/ref/api.h"
#include <stdio.h>
#include <string.h>
#include <assert.h>

int main() {
    uint8_t pk[pqcrystals_dilithium5_ref_PUBLICKEYBYTES];
    uint8_t sk[pqcrystals_dilithium5_ref_SECRETKEYBYTES];
    uint8_t sig[pqcrystals_dilithium5_ref_BYTES];
    size_t siglen = 0;
    const char msg[] = "test message for dilithium";
    int ret;

    printf("dilithium5 PUBLICKEYBYTES=%d, SECRETKEYBYTES=%d, BYTES=%d\n", pqcrystals_dilithium5_ref_PUBLICKEYBYTES, pqcrystals_dilithium5_ref_SECRETKEYBYTES, pqcrystals_dilithium5_ref_BYTES);

    ret = pqcrystals_dilithium5_ref_keypair(pk, sk);
    printf("keypair ret=%d\n", ret);
    assert(ret == 0);

    ret = pqcrystals_dilithium5_ref_signature(sig, &siglen, (const uint8_t*)msg, strlen(msg), NULL, 0, sk);
    printf("sign ret=%d, siglen=%zu\n", ret, siglen);
    assert(ret == 0);

    printf("sig (first 32): ");
    for (size_t i = 0; i < 32; ++i) printf("%02x", sig[i]);
    printf("\nsig (last 32): ");
    for (size_t i = (siglen>32?siglen-32:0); i < siglen; ++i) printf("%02x", sig[i]);
    printf("\n");

    ret = pqcrystals_dilithium5_ref_verify(sig, siglen, (const uint8_t*)msg, strlen(msg), NULL, 0, pk);
    printf("verify ret=%d\n", ret);
    assert(ret == 0);

    printf("Minimal Dilithium5 ref test PASSED.\n");
    return 0;
}
