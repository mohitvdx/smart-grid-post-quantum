#include "../third_party/dilithium/dilithium_wrapper.h"
#include "../third_party/dilithium/ref/sign.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <time.h>

void test_dilithium_keygen() {
    unsigned char pk[DILITHIUM5_PUBLIC_KEY_BYTES];
    unsigned char sk[DILITHIUM5_SECRET_KEY_BYTES];
    int ret = dilithium5_keypair(pk, sk);
    assert(ret == 0);
    printf("test_dilithium_keygen passed\n");
}

void test_dilithium_sign_verify() {
    unsigned char pk[DILITHIUM5_PUBLIC_KEY_BYTES];
    unsigned char sk[DILITHIUM5_SECRET_KEY_BYTES];
    dilithium5_keypair(pk, sk);
    const char msg[] = "test message for dilithium";
    unsigned char sig[DILITHIUM5_SIGNATURE_BYTES];
    size_t siglen = 0;
    printf("pk: ");
    for (int i = 0; i < 32; ++i) printf("%02x", pk[i]);
    printf(" ... ");
    for (int i = 2592-32; i < 2592; ++i) printf("%02x", pk[i]);
    printf("\n");
    printf("sk: ");
    for (int i = 0; i < 16; ++i) printf("%02x", sk[i]);
    printf(" ... ");
    for (int i = 4864-16; i < 4864; ++i) printf("%02x", sk[i]);
    printf("\n");
    printf("msg: ");
    for (size_t i = 0; i < strlen(msg); ++i) printf("%02x ", ((unsigned char*)msg)[i]);
    printf("\n");
    memset(sig, 0, sizeof(sig));
    int ret = dilithium5_sign(sig, &siglen, (const unsigned char*)msg, strlen(msg), sk);
    printf("sign returned %d, siglen=%zu\n", ret, siglen);
    printf("siglen after sign: %zu\n", siglen);
    printf("siglen after sign: %zu\n", siglen);
    printf("sig (first 32): ");
    for (size_t i = 0; i < 32; ++i) printf("%02x", sig[i]);
    printf("\nsig (last 32): ");
    for (size_t i = (siglen>32?siglen-32:0); i < siglen; ++i) printf("%02x", sig[i]);
    printf("\n");
    printf("sig: ");
    for (size_t i = 0; i < siglen; ++i) {
        printf("%02x", sig[i]);
        if ((i+1)%32==0) printf("\n");
    }
    printf("\n");
    if (ret != 0) {
        printf("Dilithium sign failed: ret=%d, siglen=%zu\n", ret, siglen);
    }
    ret = dilithium5_verify(sig, siglen, (const unsigned char*)msg, strlen(msg), pk);
    printf("verify returned %d\n", ret);
    if (ret != 0) {
        printf("Dilithium verify failed: ret=%d\n", ret);
        printf("siglen used for verify: %zu\n", siglen);
        printf("pk for verify (first 32): ");
        for (int i = 0; i < 32; ++i) printf("%02x", pk[i]);
        printf("\nmsg for verify (first 32): ");
        for (int i = 0; i < 32 && i < strlen(msg); ++i) printf("%02x", ((unsigned char*)msg)[i]);
        printf("\n");
    }
    assert(ret == 0);

    printf("test_dilithium_sign_verify passed\n");
}

void test_dilithium_wrong_sig() {
    unsigned char pk[DILITHIUM5_PUBLIC_KEY_BYTES];
    unsigned char sk[DILITHIUM5_SECRET_KEY_BYTES];
    dilithium5_keypair(pk, sk);
    const char msg[] = "test message for dilithium";
    unsigned char sig[DILITHIUM5_SIGNATURE_BYTES];
    memset(sig, 0, sizeof(sig));
    size_t siglen = 0;
    dilithium5_sign(sig, &siglen, (const unsigned char*)msg, strlen(msg), sk);
    // Tamper with signature
    sig[0] ^= 0xFF;
    int ret = dilithium5_verify(sig, siglen, (const unsigned char*)msg, strlen(msg), pk);
    assert(ret != 0);
    printf("test_dilithium_wrong_sig passed\n");
}

void test_dilithium_wrong_key() {
    unsigned char pk1[2592], pk2[2592];
    unsigned char sk1[4864], sk2[4864];
    int keygen_ret1 = dilithium5_keypair(pk1, sk1);
    int keygen_ret2 = dilithium5_keypair(pk2, sk2);
    printf("dilithium5_keypair1 returned %d\n", keygen_ret1);
    printf("dilithium5_keypair2 returned %d\n", keygen_ret2);
    if (keygen_ret1 != 0 || keygen_ret2 != 0) {
        printf("Dilithium keygen failed!\n");
        return;
    }
    const char msg[] = "test message for dilithium";
    unsigned char sig[DILITHIUM5_SIGNATURE_BYTES];
    memset(sig, 0, sizeof(sig));
    size_t siglen = 0;
    dilithium5_sign(sig, &siglen, (const unsigned char*)msg, strlen(msg), sk1);
    int ret = dilithium5_verify(sig, siglen, (const unsigned char*)msg, strlen(msg), pk2);
    assert(ret != 0);
    printf("test_dilithium_wrong_key passed\n");
}

void test_dilithium_auth_timing() {
    unsigned char pk[DILITHIUM5_PUBLIC_KEY_BYTES];
    unsigned char sk[DILITHIUM5_SECRET_KEY_BYTES];
    dilithium5_keypair(pk, sk);
    const char msg[] = "timing test message for dilithium";
    unsigned char sig[DILITHIUM5_SIGNATURE_BYTES];
    size_t siglen = 0;
    clock_t start = clock();
    dilithium5_sign(sig, &siglen, (const unsigned char*)msg, strlen(msg), sk);
    clock_t mid = clock();
    int ret = dilithium5_verify(sig, siglen, (const unsigned char*)msg, strlen(msg), pk);
    clock_t end = clock();
    assert(ret == 0);
    double sign_time_ms = (double)(mid - start) * 1000.0 / CLOCKS_PER_SEC;
    double verify_time_ms = (double)(end - mid) * 1000.0 / CLOCKS_PER_SEC;
    printf("Dilithium5 sign time: %.2f ms, verify time: %.2f ms\n", sign_time_ms, verify_time_ms);
}

int main() {
    test_dilithium_keygen();
    test_dilithium_sign_verify();
    test_dilithium_wrong_sig();
    test_dilithium_wrong_key();
    test_dilithium_auth_timing();
    printf("All Dilithium authentication tests passed\n");
    return 0;
}
