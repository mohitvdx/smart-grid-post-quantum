#ifndef NTT_H
#define NTT_H
#include <stdint.h>
#include <stddef.h>

// NTT parameters
// q must be a prime of the form k*2^n + 1 for NTT of size n=2^k
// root is a primitive n-th root of unity mod q
// For testing, use small N and q, e.g. N=8, q=17, root=3

#ifdef __cplusplus
extern "C" {
#endif

void ntt_forward(int64_t* a, size_t N, int64_t q, int64_t root);
void ntt_inverse(int64_t* a, size_t N, int64_t q, int64_t root);

// Negacyclic convolution: result = a * b mod (x^N + 1), all mod q
// psi must be a primitive 2N-th root of unity: psi^N ≡ -1 mod q
void negacyclic_convolution(int64_t* result, const int64_t* a, const int64_t* b, size_t N, int64_t q, int64_t root, int64_t psi);

// Utility: bit-reverse permutation
void bit_reverse(int64_t* a, size_t N);

#ifdef __cplusplus
}
#endif

#endif // NTT_H
