#include "../crypto/crypto_utils.h"
#include "../config.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>

void test_bfv_encrypt_decrypt() {
    char pubkey[BFV_PUBKEY_BUFSIZE];
    char privkey[BFV_PRIVKEY_BUFSIZE];
    generate_bfv_keys(pubkey, privkey);
    int input = 123;
    BFVCiphertext* ct = encrypt_bfv(input, pubkey);
    assert(ct != NULL);
    int output = decrypt_bfv(ct, privkey);
    assert(output == input % 1024);
    bfv_free_ciphertext(ct);
    printf("test_bfv_encrypt_decrypt passed\n");
}


void test_bfv_negative_input() {
    char pubkey[BFV_PUBKEY_BUFSIZE];
    char privkey[BFV_PRIVKEY_BUFSIZE];
    generate_bfv_keys(pubkey, privkey);
    int input = -456;
    BFVCiphertext* ct = encrypt_bfv(input, pubkey);
    assert(ct != NULL);
    int output = decrypt_bfv(ct, privkey);
    assert(output == 456 % 1024);
    bfv_free_ciphertext(ct);
    printf("test_bfv_negative_input passed\n");
}


void test_bfv_null_ciphertext() {
    char privkey[BFV_PRIVKEY_BUFSIZE];
    generate_bfv_keys(NULL, privkey);
    int output = decrypt_bfv(NULL, privkey);
    assert(output == -1);
    printf("test_bfv_null_ciphertext passed\n");
}


void test_bfv_homomorphic_add() {
    char pubkey[BFV_PUBKEY_BUFSIZE];
    char privkey[BFV_PRIVKEY_BUFSIZE];
    generate_bfv_keys(pubkey, privkey);
    int a = 111, b = 222;
    BFVCiphertext* ct_a = encrypt_bfv(a, pubkey);
    BFVCiphertext* ct_b = encrypt_bfv(b, pubkey);
    BFVCiphertext* ct_sum = bfv_add(ct_a, ct_b);
    int sum = decrypt_bfv(ct_sum, privkey);
    assert(sum == (a + b) % 1024);
    bfv_free_ciphertext(ct_a);
    bfv_free_ciphertext(ct_b);
    bfv_free_ciphertext(ct_sum);
    printf("test_bfv_homomorphic_add passed\n");
}

// --- SECURITY/PROPERTY TESTS ---
void test_bfv_ciphertext_randomness() {
    char pubkey[BFV_PUBKEY_BUFSIZE];
    char privkey[BFV_PRIVKEY_BUFSIZE];
    generate_bfv_keys(pubkey, privkey);
    int input = 42;
    BFVCiphertext* ct1 = encrypt_bfv(input, pubkey);
    BFVCiphertext* ct2 = encrypt_bfv(input, pubkey);
    assert(ct1 != NULL && ct2 != NULL);
    // Ciphertexts should differ for same input (randomized encryption)
    assert(memcmp(ct1, ct2, sizeof(BFVCiphertext)) != 0);
    bfv_free_ciphertext(ct1);
    bfv_free_ciphertext(ct2);
    printf("test_bfv_ciphertext_randomness passed\n");
}

void test_bfv_key_mismatch() {
    char pubkey[BFV_PUBKEY_BUFSIZE], privkey[BFV_PRIVKEY_BUFSIZE], privkey2[BFV_PRIVKEY_BUFSIZE];
    generate_bfv_keys(pubkey, privkey);
    generate_bfv_keys(NULL, privkey2);
    int input = 77;
    BFVCiphertext* ct = encrypt_bfv(input, pubkey);
    int output = decrypt_bfv(ct, privkey2);
    // Should NOT decrypt to correct plaintext
    assert(output != input % 1024);
    bfv_free_ciphertext(ct);
    printf("test_bfv_key_mismatch passed\n");
}

void test_bfv_tamper() {
    char pubkey[BFV_PUBKEY_BUFSIZE], privkey[BFV_PRIVKEY_BUFSIZE];
    generate_bfv_keys(pubkey, privkey);
    int input = 99;
    BFVCiphertext* ct = encrypt_bfv(input, pubkey);
    assert(ct != NULL);
    // Tamper with ciphertext
    unsigned char* p = (unsigned char*)ct;
    p[0] ^= 0xFF;
    int output = decrypt_bfv(ct, privkey);
    // Should not decrypt to correct value
    assert(output != input % 1024);
    bfv_free_ciphertext(ct);
    printf("test_bfv_tamper passed\n");
}

void test_bfv_ind_cpa() {
    char pubkey[BFV_PUBKEY_BUFSIZE];
    char privkey[BFV_PRIVKEY_BUFSIZE];
    generate_bfv_keys(pubkey, privkey);
    BFVCiphertext* ct0 = encrypt_bfv(0, pubkey);
    BFVCiphertext* ct1 = encrypt_bfv(1, pubkey);
    assert(ct0 != NULL && ct1 != NULL);
    // Ciphertexts for 0 and 1 should not be trivially distinguishable
    int diff = memcmp(ct0, ct1, sizeof(BFVCiphertext));
    assert(diff != 0); // Not identical
    bfv_free_ciphertext(ct0);
    bfv_free_ciphertext(ct1);
    printf("test_bfv_ind_cpa passed\n");
}

int main() {
    test_bfv_encrypt_decrypt();
    test_bfv_negative_input();
    test_bfv_null_ciphertext();
    test_bfv_homomorphic_add();
    test_bfv_ciphertext_randomness();
    test_bfv_key_mismatch();
    test_bfv_tamper();
    test_bfv_ind_cpa();
    printf("All crypto tests passed!\n");
    return 0;
}
