#include "ntt.h"
#include <stdint.h>
#include <stddef.h>

// Compute (a * b) % q, handling negatives
static int64_t mulmod(int64_t a, int64_t b, int64_t q) {
    int64_t res = (a * b) % q;
    if (res < 0) res += q;
    return res;
}

// Compute (a + b) % q
static int64_t addmod(int64_t a, int64_t b, int64_t q) {
    int64_t res = (a + b) % q;
    if (res < 0) res += q;
    return res;
}

// Compute (a - b) % q
static int64_t submod(int64_t a, int64_t b, int64_t q) {
    int64_t res = (a - b) % q;
    if (res < 0) res += q;
    return res;
}

// Bit-reverse permutation
void bit_reverse(int64_t* a, size_t N) {
    size_t j = 0;
    for (size_t i = 1; i < N; ++i) {
        size_t bit = N >> 1;
        while (j & bit) {
            j ^= bit;
            bit >>= 1;
        }
        j ^= bit;
        if (i < j) {
            int64_t tmp = a[i];
            a[i] = a[j];
            a[j] = tmp;
        }
    }
}

// Forward NTT (in-place, decimation-in-time)
void ntt_forward(int64_t* a, size_t N, int64_t q, int64_t root) {
    bit_reverse(a, N);
    for (size_t len = 2; len <= N; len <<= 1) {
        int64_t wlen = 1;
        // Compute wlen = root^(N/len) mod q
        for (size_t i = 0; i < N / len; ++i)
            wlen = mulmod(wlen, root, q);
        for (size_t i = 0; i < N; i += len) {
            int64_t w = 1;
            for (size_t j = 0; j < len / 2; ++j) {
                int64_t u = a[i + j];
                int64_t v = mulmod(a[i + j + len / 2], w, q);
                a[i + j] = addmod(u, v, q);
                a[i + j + len / 2] = submod(u, v, q);
                w = mulmod(w, wlen, q);
            }
        }
    }
}

// Compute modular inverse using extended Euclidean algorithm
template<typename T>
static T modinv(T a, T m) {
    T m0 = m, t, q;
    T x0 = 0, x1 = 1;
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

// Inverse NTT (in-place, decimation-in-time)
void ntt_inverse(int64_t* a, size_t N, int64_t q, int64_t root) {
    // Compute inverse root
    int64_t inv_root = modinv(root, q);
    bit_reverse(a, N);
    for (size_t len = 2; len <= N; len <<= 1) {
        int64_t wlen = 1;
        for (size_t i = 0; i < N / len; ++i)
            wlen = mulmod(wlen, inv_root, q);
        for (size_t i = 0; i < N; i += len) {
            int64_t w = 1;
            for (size_t j = 0; j < len / 2; ++j) {
                int64_t u = a[i + j];
                int64_t v = mulmod(a[i + j + len / 2], w, q);
                a[i + j] = addmod(u, v, q);
                a[i + j + len / 2] = submod(u, v, q);
                w = mulmod(w, wlen, q);
            }
        }
    }
    // Divide all by N (modular inverse)
    int64_t inv_N = modinv((int64_t)N, q);
    for (size_t i = 0; i < N; ++i)
        a[i] = mulmod(a[i], inv_N, q);
}
