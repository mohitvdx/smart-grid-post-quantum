#include "ntt.h"
#include <stdio.h>
#include <stdint.h>
#include <string.h>

// Test parameters: N=8, q=17, root=3 (3^8 mod 17 = 1, 3^k != 1 for 1<=k<8)
#define N 8
#define Q 17
#define ROOT 3

void print_poly(const char* label, int64_t* a) {
    printf("%s:", label);
    for (int i = 0; i < N; ++i) printf(" %lld", a[i]);
    printf("\n");
}

int main() {
    int64_t a[N] = {1,2,3,4,5,6,7,8};
    int64_t b[N];

    printf("==== NTT Forward/Inverse Test ====""\n");
    print_poly("Input", a);
    memcpy(b, a, sizeof(a));
    printf("Parameters: N=%d Q=%d ROOT=%d\n", N, Q, ROOT);
    // Print powers of root
    int64_t r = 1;
    printf("root powers:");
    for (int i = 0; i < N; ++i) {
        printf(" %lld", r);
        r = (r * ROOT) % Q;
    }
    printf("\n");
    ntt_forward(b, N, Q, ROOT);
    print_poly("NTT", b);
    ntt_inverse(b, N, Q, ROOT);
    print_poly("INTT", b);
    int ok = 1;
    for (int i = 0; i < N; ++i) {
        if ((a[i] - b[i]) % Q != 0) ok = 0;
    }
    printf("NTT/INTT roundtrip %s\n", ok ? "PASS" : "FAIL");

    // Test negacyclic convolution property: result = a * c mod (x^N + 1)
    int64_t c[N] = {8,7,6,5,4,3,2,1};
    int64_t negacyc[N];
    int64_t psi = 6; // psi^8 = -1 mod 17
    int64_t negacyclic_root = 2; // root = psi^2 = 36 mod 17 = 2
    negacyclic_convolution(negacyc, a, c, N, Q, negacyclic_root, psi);
    print_poly("Negacyclic NTT conv", negacyc);
    // Compute schoolbook negacyclic convolution mod x^N+1
    int64_t conv[N] = {0};
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j) {
            int idx = (i + j) % N;
            int64_t sign = ((i + j) >= N) ? -1 : 1;
            conv[idx] = (conv[idx] + sign * a[i]*c[j]) % Q;
            if (conv[idx] < 0) conv[idx] += Q;
        }
    print_poly("Schoolbook negacyclic", conv);
    ok = 1;
    for (int i = 0; i < N; ++i) if ((negacyc[i] - conv[i]) % Q != 0) ok = 0;
    printf("Negacyclic NTT convolution %s\n", ok ? "PASS" : "FAIL");

    return 0;
}
