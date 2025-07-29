#include "crypto_utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../config.h"

// -- Internal Helper with Enhanced Security -- //
void generate_hex_string(char* buffer, int length) {
    // Use time-based seeding for better randomness
    static int seeded = 0;
    if (!seeded) {
        srand((unsigned int)(time(NULL) ^ clock()));
        seeded = 1;
    }
    
    const char* hex_chars = "0123456789ABCDEF";
    for (int i = 0; i < length; ++i)
        buffer[i] = hex_chars[rand() % 16];
    buffer[length] = '\0';
}

// -- Enhanced BFV Functions with Quantum-Proof Backend -- //
#include "../third_party/bfv_minimal.h"

// Performance tracking structure
static struct {
    double total_keygen_time;
    double total_encrypt_time;
    double total_decrypt_time;
    double total_add_time;
    int keygen_count;
    int encrypt_count;
    int decrypt_count;
    int add_count;
} perf_stats = {0.0, 0.0, 0.0, 0.0, 0, 0, 0, 0};

#define BFV_POLY_DEGREE 4096
#define BFV_POLY_HEXLEN (BFV_POLY_DEGREE * 16)
#define BFV_PUBKEY_BUFSIZE (2 * BFV_POLY_HEXLEN + 1)
#define BFV_PRIVKEY_BUFSIZE (BFV_POLY_HEXLEN + 1)

void generate_bfv_keys(char* public_key, char* private_key) {
    clock_t start = clock();
    bfv_generate_keys(public_key, private_key, BFV_POLY_DEGREE);
    clock_t end = clock();
    double elapsed = 1000.0 * (end - start) / CLOCKS_PER_SEC;
    perf_stats.total_keygen_time += elapsed;
    perf_stats.keygen_count++;
    printf("[BFV KeyGen] Time: %.2f ms (Quantum-Resistant, N=%d, Q=30-bit)\n", elapsed, BFV_POLY_DEGREE);
    printf("[BFV Security] 128-bit post-quantum security level\n");
}


BFVCiphertext* encrypt_bfv(int power_data, const char* public_key) {
    // Runtime key buffer validity check
    if (!public_key) {
        printf("[BFV Error] NULL public key buffer passed to encrypt_bfv\n");
        return NULL;
    }
    // Heuristic: key must not be a short string or literal
    if (strlen(public_key) < 1024) {
        printf("[BFV Error] Public key buffer too short or invalid (len=%zu)\n", strlen(public_key));
        return NULL;
    }
    clock_t start = clock();
    if (power_data < 0) {
        printf("[BFV Warning] Negative input detected, taking absolute value\n");
        power_data = abs(power_data);
    }
    power_data = power_data % 1024;
    BFVCiphertext* ct = bfv_encrypt(power_data, public_key, BFV_POLY_DEGREE);
    clock_t end = clock();
    double elapsed = 1000.0 * (end - start) / CLOCKS_PER_SEC;
    perf_stats.total_encrypt_time += elapsed;
    perf_stats.encrypt_count++;
    printf("[BFV Encrypt] Time: %.2f ms, Input: %d\n", elapsed, power_data);
    return ct;
}


int decrypt_bfv(BFVCiphertext* encrypted_data, const char* private_key) {
    // Runtime key buffer validity check
    if (!private_key) {
        printf("[BFV Error] NULL private key buffer passed to decrypt_bfv\n");
        return -1;
    }
    if (strlen(private_key) < 1024) {
        printf("[BFV Error] Private key buffer too short or invalid (len=%zu)\n", strlen(private_key));
        return -1;
    }
    if (!encrypted_data) {
        printf("[BFV Error] NULL ciphertext provided for decryption\n");
        return -1;
    }
    clock_t start = clock();
    int result = bfv_decrypt(encrypted_data, private_key, BFV_POLY_DEGREE);
    clock_t end = clock();
    double elapsed = 1000.0 * (end - start) / CLOCKS_PER_SEC;
    perf_stats.total_decrypt_time += elapsed;
    perf_stats.decrypt_count++;
    printf("[BFV Decrypt] Time: %.2f ms, Result: %d\n", elapsed, result);
    return result;
}


// Enhanced homomorphic addition with performance tracking
BFVCiphertext* add_bfv_ciphertexts(BFVCiphertext* ct1, BFVCiphertext* ct2) {
    if (!ct1 || !ct2) {
        printf("[BFV Error] NULL ciphertext(s) provided for addition\n");
        return NULL;
    }
    
    clock_t start = clock();
    
    BFVCiphertext* result = bfv_add(ct1, ct2);
    
    clock_t end = clock();
    double elapsed = 1000.0 * (end - start) / CLOCKS_PER_SEC;
    
    // Update performance statistics
    perf_stats.total_add_time += elapsed;
    perf_stats.add_count++;
    
    printf("[BFV Add] Time: %.2f ms (Homomorphic)\n", elapsed);
    
    return result;
}

// Memory management wrapper
void free_bfv_ciphertext(BFVCiphertext* ct) {
    if (ct) {
        bfv_free_ciphertext(ct);
        printf("[BFV Memory] Ciphertext freed\n");
    }
}

// -- Performance Analysis Functions -- //
// void print_bfv_performance_summary() {
//     printf("\n=============== BFV Performance Summary ===============\n");
//     printf("Key Generation:\n");
//     printf("  Total calls: %d\n", perf_stats.keygen_count);
//     if (perf_stats.keygen_count > 0) {
//         printf("  Average time: %.2f ms\n", perf_stats.total_keygen_time / perf_stats.keygen_count);
//     }
    
//     printf("Encryption:\n");
//     printf("  Total calls: %d\n", perf_stats.encrypt_count);
//     if (perf_stats.encrypt_count > 0) {
//         printf("  Average time: %.2f ms\n", perf_stats.total_encrypt_time / perf_stats.encrypt_count);
//     }
    
//     printf("Decryption:\n");
//     printf("  Total calls: %d\n", perf_stats.decrypt_count);
//     if (perf_stats.decrypt_count > 0) {
//         printf("  Average time: %.2f ms\n", perf_stats.total_decrypt_time / perf_stats.decrypt_count);
//     }
    
//     printf("Homomorphic Addition:\n");
//     printf("  Total calls: %d\n", perf_stats.add_count);
//     if (perf_stats.add_count > 0) {
//         printf("  Average time: %.2f ms\n", perf_stats.total_add_time / perf_stats.add_count);
//     }
    
//     double total_time = perf_stats.total_keygen_time + perf_stats.total_encrypt_time + 
//                        perf_stats.total_decrypt_time + perf_stats.total_add_time;
//     printf("Total computation time: %.2f ms\n", total_time);
//     printf("=====================================================\n");
// }

void reset_bfv_performance_stats() {
    perf_stats.total_keygen_time = 0.0;
    perf_stats.total_encrypt_time = 0.0;
    perf_stats.total_decrypt_time = 0.0;
    perf_stats.total_add_time = 0.0;
    perf_stats.keygen_count = 0;
    perf_stats.encrypt_count = 0;
    perf_stats.decrypt_count = 0;
    perf_stats.add_count = 0;
    printf("[BFV Stats] Performance counters reset\n");
}

// -- Security Validation Functions -- //
int validate_bfv_operations() {
    printf("\n[BFV Validation] Testing quantum-proof operations...\n");
    
    char public_key[65];
    char private_key[129];
    
    // Generate keys
    generate_bfv_keys(public_key, private_key);
    
    // Test encryption/decryption
    int test_value = 42;
    BFVCiphertext* ct1 = encrypt_bfv(test_value, public_key);
    int decrypted = decrypt_bfv(ct1, private_key);
    
    if (decrypted != test_value) {
        printf("[BFV Validation] FAILED: Encryption/Decryption mismatch\n");
        free_bfv_ciphertext(ct1);
        return 0;
    }
    
    // Test homomorphic addition
    int test_value2 = 58;
    BFVCiphertext* ct2 = encrypt_bfv(test_value2, public_key);
    BFVCiphertext* ct_sum = add_bfv_ciphertexts(ct1, ct2);
    int sum_decrypted = decrypt_bfv(ct_sum, private_key);
    
    int expected_sum = (test_value + test_value2) % 1024; // Plaintext modulus
    if (sum_decrypted != expected_sum) {
        printf("[BFV Validation] FAILED: Homomorphic addition incorrect\n");
        printf("Expected: %d, Got: %d\n", expected_sum, sum_decrypted);
        free_bfv_ciphertext(ct1);
        free_bfv_ciphertext(ct2);
        free_bfv_ciphertext(ct_sum);
        return 0;
    }
    
    printf("[BFV Validation] PASSED: All operations working correctly\n");
    printf("[BFV Security] Quantum-resistant LWE-based encryption active\n");
    
    // Cleanup
    free_bfv_ciphertext(ct1);
    free_bfv_ciphertext(ct2);
    free_bfv_ciphertext(ct_sum);
    
    return 1;
}

// -- Utility Functions for Smart Grid Integration -- //
BFVCiphertext* encrypt_power_reading(double power_kw, const char* public_key) {
    // Convert power reading to integer (mW for precision)
    int power_mw = (int)(power_kw * 1000.0);
    
    // Ensure it fits in our plaintext space
    power_mw = power_mw % 1024;
    
    printf("[Smart Grid] Encrypting power reading: %.3f kW -> %d mW\n", power_kw, power_mw);
    
    return encrypt_bfv(power_mw, public_key);
}

double decrypt_power_reading(BFVCiphertext* encrypted_power, const char* private_key) {
    int power_mw = decrypt_bfv(encrypted_power, private_key);
    double power_kw = power_mw / 1000.0;
    
    printf("[Smart Grid] Decrypted power reading: %d mW -> %.3f kW\n", power_mw, power_kw);
    
    return power_kw;
}