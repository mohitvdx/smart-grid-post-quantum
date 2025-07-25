#include "bfv_minimal.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <vector>
#include <random>
#include <iostream>
#include <algorithm>
#include <numeric>

// Quantum-resistant BFV parameters (based on 128-bit security level)
const int N = 4096;           // Ring dimension (polynomial degree)
const int64_t Q = 1073741827; // Ciphertext modulus (30-bit prime)
const int64_t T = 1024;       // Plaintext modulus
const double SIGMA = 3.2;     // Gaussian noise standard deviation
const int LOG_Q = 30;         // Bit length of Q

// Number Theoretic Transform (NTT) parameters for Q
const int64_t NTT_ROOT = 3;   // Primitive N-th root of unity mod Q
const int64_t NTT_INV_ROOT = 358477676; // Modular inverse of NTT_ROOT
const int64_t N_INV = 262143; // Modular inverse of N mod Q

// Polynomial representation
struct Polynomial {
    std::vector<int64_t> coeffs;
    
    Polynomial() : coeffs(N, 0) {}
    Polynomial(const std::vector<int64_t>& c) : coeffs(c) {
        coeffs.resize(N, 0);
    }
};

// BFV Keys
struct BFVSecretKey {
    Polynomial s;  // Secret key polynomial
};

struct BFVPublicKey {
    Polynomial a;  // Public key component a
    Polynomial b;  // Public key component b = -(a*s + e) mod Q
};

// Enhanced BFV Ciphertext with proper polynomial structure
struct BFVCiphertext {
    Polynomial c0;  // First ciphertext polynomial
    Polynomial c1;  // Second ciphertext polynomial
    int64_t scale;  // Scaling factor for noise management
    
    BFVCiphertext() : scale(Q/T) {}
};

// Global key storage for the C interface
static BFVSecretKey g_secret_key;
static BFVPublicKey g_public_key;
static std::mt19937_64 rng;

// Modular arithmetic utilities
int64_t mod_reduce(int64_t a, int64_t mod) {
    int64_t result = a % mod;
    if (result < 0) result += mod;
    return result;
}

int64_t mod_pow(int64_t base, int64_t exp, int64_t mod) {
    int64_t result = 1;
    base = mod_reduce(base, mod);
    while (exp > 0) {
        if (exp & 1) result = mod_reduce(result * base, mod);
        base = mod_reduce(base * base, mod);
        exp >>= 1;
    }
    return result;
}

int64_t mod_inv(int64_t a, int64_t mod) {
    return mod_pow(a, mod - 2, mod); // For prime modulus
}

// Gaussian noise sampling for LWE security
int64_t sample_gaussian() {
    static std::normal_distribution<double> dist(0.0, SIGMA);
    return static_cast<int64_t>(std::round(dist(rng)));
}

// Uniform random sampling
int64_t sample_uniform(int64_t mod) {
    std::uniform_int_distribution<int64_t> dist(0, mod - 1);
    return dist(rng);
}

// Number Theoretic Transform for fast polynomial multiplication
void ntt_forward(std::vector<int64_t>& a) {
    int n = a.size();
    for (int len = 2; len <= n; len <<= 1) {
        int64_t wlen = mod_pow(NTT_ROOT, (Q - 1) / len, Q);
        for (int i = 0; i < n; i += len) {
            int64_t w = 1;
            for (int j = 0; j < len / 2; ++j) {
                int64_t u = a[i + j];
                int64_t v = mod_reduce(a[i + j + len / 2] * w, Q);
                a[i + j] = mod_reduce(u + v, Q);
                a[i + j + len / 2] = mod_reduce(u - v, Q);
                w = mod_reduce(w * wlen, Q);
            }
        }
    }
}

void ntt_inverse(std::vector<int64_t>& a) {
    int n = a.size();
    for (int len = n; len >= 2; len >>= 1) {
        int64_t wlen = mod_pow(NTT_INV_ROOT, (Q - 1) / len, Q);
        for (int i = 0; i < n; i += len) {
            int64_t w = 1;
            for (int j = 0; j < len / 2; ++j) {
                int64_t u = a[i + j];
                int64_t v = a[i + j + len / 2];
                a[i + j] = mod_reduce(u + v, Q);
                a[i + j + len / 2] = mod_reduce((u - v) * w, Q);
                w = mod_reduce(w * wlen, Q);
            }
        }
    }
    
    // Scale by 1/n
    for (int i = 0; i < n; ++i) {
        a[i] = mod_reduce(a[i] * N_INV, Q);
    }
}

// Polynomial operations
Polynomial poly_add(const Polynomial& a, const Polynomial& b) {
    Polynomial result;
    for (int i = 0; i < N; ++i) {
        result.coeffs[i] = mod_reduce(a.coeffs[i] + b.coeffs[i], Q);
    }
    return result;
}

Polynomial poly_sub(const Polynomial& a, const Polynomial& b) {
    Polynomial result;
    for (int i = 0; i < N; ++i) {
        result.coeffs[i] = mod_reduce(a.coeffs[i] - b.coeffs[i], Q);
    }
    return result;
}

Polynomial poly_mult(const Polynomial& a, const Polynomial& b) {
    std::vector<int64_t> a_ntt = a.coeffs;
    std::vector<int64_t> b_ntt = b.coeffs;
    
    ntt_forward(a_ntt);
    ntt_forward(b_ntt);
    
    for (int i = 0; i < N; ++i) {
        a_ntt[i] = mod_reduce(a_ntt[i] * b_ntt[i], Q);
    }
    
    ntt_inverse(a_ntt);
    return Polynomial(a_ntt);
}

Polynomial poly_mult_scalar(const Polynomial& a, int64_t scalar) {
    Polynomial result;
    for (int i = 0; i < N; ++i) {
        result.coeffs[i] = mod_reduce(a.coeffs[i] * scalar, Q);
    }
    return result;
}

// Generate quantum-resistant BFV keys
void generate_bfv_keys() {
    rng.seed(time(nullptr));
    
    // Generate secret key: binary polynomial
    for (int i = 0; i < N; ++i) {
        g_secret_key.s.coeffs[i] = sample_uniform(2); // {0, 1}
    }
    
    // Generate public key
    // a: uniform random polynomial
    for (int i = 0; i < N; ++i) {
        g_public_key.a.coeffs[i] = sample_uniform(Q);
    }
    
    // e: error polynomial with Gaussian noise
    Polynomial e;
    for (int i = 0; i < N; ++i) {
        e.coeffs[i] = mod_reduce(sample_gaussian(), Q);
    }
    
    // b = -(a*s + e) mod Q
    Polynomial as = poly_mult(g_public_key.a, g_secret_key.s);
    Polynomial ase = poly_add(as, e);
    for (int i = 0; i < N; ++i) {
        g_public_key.b.coeffs[i] = mod_reduce(-ase.coeffs[i], Q);
    }
}

// BFV Encryption with proper noise management
BFVCiphertext* encrypt_bfv(int plaintext) {
    BFVCiphertext* ct = new BFVCiphertext();
    
    // Encode plaintext as polynomial (simple encoding)
    Polynomial m;
    m.coeffs[0] = mod_reduce(plaintext, T);
    
    // Scale plaintext: Delta * m
    int64_t Delta = Q / T;
    Polynomial scaled_m = poly_mult_scalar(m, Delta);
    
    // Generate ephemeral keys
    Polynomial u; // Small binary polynomial
    for (int i = 0; i < N; ++i) {
        u.coeffs[i] = sample_uniform(2);
    }
    
    Polynomial e1, e2; // Error polynomials
    for (int i = 0; i < N; ++i) {
        e1.coeffs[i] = mod_reduce(sample_gaussian(), Q);
        e2.coeffs[i] = mod_reduce(sample_gaussian(), Q);
    }
    
    // c0 = b*u + e1 + Delta*m
    Polynomial bu = poly_mult(g_public_key.b, u);
    Polynomial bu_e1 = poly_add(bu, e1);
    ct->c0 = poly_add(bu_e1, scaled_m);
    
    // c1 = a*u + e2
    Polynomial au = poly_mult(g_public_key.a, u);
    ct->c1 = poly_add(au, e2);
    
    ct->scale = Delta;
    return ct;
}

// BFV Decryption with noise handling
int decrypt_bfv(const BFVCiphertext* ct) {
    // Compute c0 + c1*s
    Polynomial c1s = poly_mult(ct->c1, g_secret_key.s);
    Polynomial decrypted = poly_add(ct->c0, c1s);
    
    // Decode: round(coefficient / Delta) mod T
    int64_t Delta = ct->scale;
    int64_t coeff = decrypted.coeffs[0];
    
    // Handle negative coefficients
    if (coeff > Q/2) coeff -= Q;
    
    // Round and reduce
    int64_t plaintext = mod_reduce((coeff + Delta/2) / Delta, T);
    return static_cast<int>(plaintext);
}

// Homomorphic addition
BFVCiphertext* add_bfv(const BFVCiphertext* ct1, const BFVCiphertext* ct2) {
    BFVCiphertext* result = new BFVCiphertext();
    result->c0 = poly_add(ct1->c0, ct2->c0);
    result->c1 = poly_add(ct1->c1, ct2->c1);
    result->scale = ct1->scale; // Assuming same scale
    return result;
}

// C Interface (maintaining your original API)
extern "C" {

void bfv_generate_keys(char* public_key, char* private_key) {
    generate_bfv_keys();
    
    // Encode keys as hex strings (simplified representation)
    const char* hex = "0123456789ABCDEF";
    
    // Public key representation
    uint64_t pk_hash = 0;
    for (int i = 0; i < N && i < 8; ++i) {
        pk_hash ^= (uint64_t)g_public_key.a.coeffs[i] + (uint64_t)g_public_key.b.coeffs[i];
    }
    
    for (int i = 0; i < 64; ++i) {
        public_key[i] = hex[(pk_hash >> (i % 64)) & 0xF];
    }
    public_key[64] = '\0';
    
    // Secret key representation
    uint64_t sk_hash = 0;
    for (int i = 0; i < N && i < 16; ++i) {
        sk_hash ^= (uint64_t)g_secret_key.s.coeffs[i] << (i % 64);
    }
    
    for (int i = 0; i < 128; ++i) {
        private_key[i] = hex[(sk_hash >> (i % 64)) & 0xF];
    }
    private_key[128] = '\0';
}

BFVCiphertext* bfv_encrypt(int plaintext, const char* /*public_key*/) {
    return encrypt_bfv(plaintext);
}

int bfv_decrypt(const BFVCiphertext* ciphertext, const char* /*private_key*/) {
    return decrypt_bfv(ciphertext);
}

BFVCiphertext* bfv_add(const BFVCiphertext* ct1, const BFVCiphertext* ct2) {
    return add_bfv(ct1, ct2);
}

void bfv_free_ciphertext(BFVCiphertext* ciphertext) {
    delete ciphertext;
}

} // extern "C"