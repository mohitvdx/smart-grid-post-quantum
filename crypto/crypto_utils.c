#include "crypto_utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../config.h"

// -- Internal Helper -- //

void generate_hex_string(char* buffer, int length) {
    const char* hex_chars = "0123456789ABCDEF";
    for (int i = 0; i < length; ++i)
        buffer[i] = hex_chars[rand() % 16];
    buffer[length] = '\0';
}


// -- BFV Functions (real minimal C++ backend) -- //
#include "../third_party/bfv_minimal.h"

void generate_bfv_keys(char* public_key, char* private_key) {
    clock_t start = clock();
    bfv_generate_keys(public_key, private_key);
    clock_t end = clock();
    printf("[BFV KeyGen] Time: %.2f ms\n", 1000.0 * (end - start) / CLOCKS_PER_SEC);
}

BFVCiphertext* encrypt_bfv(int power_data, const char* public_key) {
    clock_t start = clock();
    BFVCiphertext* ct = bfv_encrypt(power_data, public_key);
    clock_t end = clock();
    printf("[BFV Encrypt] Time: %.2f ms\n", 1000.0 * (end - start) / CLOCKS_PER_SEC);
    return ct;
}

int decrypt_bfv(BFVCiphertext* encrypted_data, const char* private_key) {
    clock_t start = clock();
    int result = bfv_decrypt(encrypted_data, private_key);
    clock_t end = clock();
    printf("[BFV Decrypt] Time: %.2f ms\n", 1000.0 * (end - start) / CLOCKS_PER_SEC);
    return result;
}
