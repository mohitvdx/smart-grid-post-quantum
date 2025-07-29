#include "ntt.h"
#include <stdint.h>
#include <stddef.h>
#include <math.h>

// Helper: modular exponentiation
static int64_t powmod(int64_t base, int64_t exp, int64_t mod) {
    int64_t res = 1;
    base %= mod;
    while (exp > 0) {
        if (exp & 1) res = (res * base) % mod;
        base = (base * base) % mod;
        exp >>= 1;
    }
    return res;
}

// Helper: modular inverse
static int64_t modinv(int64_t a, int64_t m) {
    int64_t m0 = m, t, q;
    int64_t x0 = 0, x1 = 1;
    if (m == 1) return 0;
    while (a > 1) {
        q = a / m;
        t = m;
        m = a % m, a = t;
        t = x0;
        x0 = x1 - q * x0;
        x1 = t;
    }
    if (x1 < 0) x1 += m0;
    return x1;
}

// Negacyclic convolution using NTT and pre/post-twisting
void negacyclic_convolution(int64_t* result, const int64_t* a, const int64_t* b, size_t N, int64_t q, int64_t root, int64_t psi) {
    int64_t psi_inv = modinv(psi, q);
    int64_t a_tw[N], b_tw[N];
    // Pre-twist
    for (size_t i = 0; i < N; ++i) {
        a_tw[i] = (a[i] * powmod(psi, i, q)) % q;
        if (a_tw[i] < 0) a_tw[i] += q;
        b_tw[i] = (b[i] * powmod(psi, i, q)) % q;
        if (b_tw[i] < 0) b_tw[i] += q;
    }
    // NTT
    ntt_forward(a_tw, N, q, root);
    ntt_forward(b_tw, N, q, root);
    // Pointwise multiply
    for (size_t i = 0; i < N; ++i) {
        a_tw[i] = (a_tw[i] * b_tw[i]) % q;
        if (a_tw[i] < 0) a_tw[i] += q;
    }
    // Inverse NTT
    ntt_inverse(a_tw, N, q, root);
    // Post-twist
    for (size_t i = 0; i < N; ++i) {
        result[i] = (a_tw[i] * powmod(psi_inv, i, q)) % q;
        if (result[i] < 0) result[i] += q;
    }
}
