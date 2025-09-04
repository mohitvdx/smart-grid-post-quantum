#include "bfv_minimal.h"
#include "bfv_poly_serial.h"
#include <cstdlib>
#include <cstring>
#include "ntt.h"
#include <cmath>
#include <random>
#include <iostream>
#include <algorithm>
#include <numeric>

const int N = 4096;
const int64_t Q = 1073741827;
const int64_t T = 1024;
const double SIGMA = 3.2;
const int LOG_Q = 30;
const int64_t NTT_ROOT = 3;
const int64_t NTT_INV_ROOT = 358477676;
const int64_t N_INV = 262143;

struct Polynomial
{
    std::vector<int64_t> coeffs;
    Polynomial() : coeffs(N, 0) {}
    Polynomial(const std::vector<int64_t> &c) : coeffs(c)
    {
        coeffs.resize(N, 0);
    }
};

struct BFVSecretKey
{
    Polynomial s;
};

struct BFVPublicKey
{
    Polynomial a;
    Polynomial b;
};

struct BFVCiphertext
{
    Polynomial c0;
    Polynomial c1;
    int64_t scale;
    BFVCiphertext() : scale(Q / T) {}
};

static BFVSecretKey g_secret_key;
static BFVPublicKey g_public_key;
static std::mt19937_64 rng;

int64_t mod_reduce(int64_t a, int64_t mod)
{
    int64_t result = a % mod;
    if (result < 0)
        result += mod;
    return result;
}

int64_t mod_pow(int64_t base, int64_t exp, int64_t mod)
{
    int64_t result = 1;
    base = mod_reduce(base, mod);
    while (exp > 0)
    {
        if (exp & 1)
            result = mod_reduce(result * base, mod);
        base = mod_reduce(base * base, mod);
        exp >>= 1;
    }
    return result;
}

int64_t mod_inv(int64_t a, int64_t mod)
{
    return mod_pow(a, mod - 2, mod);
}

int64_t sample_gaussian()
{
    static std::normal_distribution<double> dist(0.0, SIGMA);
    static int gaussian_count = 0;
    int64_t val = static_cast<int64_t>(std::round(dist(rng)));
    if (gaussian_count < 8)
    {
        printf("[BFV DEBUG] sample_gaussian[%d]=%lld\n", gaussian_count, val);
        gaussian_count++;
    }
    return val;
}

int64_t sample_uniform(int64_t mod)
{
    static int uniform_count = 0;
    std::uniform_int_distribution<int64_t> dist(0, mod - 1);
    int64_t val = dist(rng);
    if (uniform_count < 8)
    {
        printf("[BFV DEBUG] sample_uniform[%d]=%lld\n", uniform_count, val);
        uniform_count++;
    }
    return val;
}

void ntt_forward(std::vector<int64_t> &a)
{
    int n = a.size();
    for (int len = 2; len <= n; len <<= 1)
    {
        int64_t wlen = mod_pow(NTT_ROOT, (Q - 1) / len, Q);
        for (int i = 0; i < n; i += len)
        {
            int64_t w = 1;
            for (int j = 0; j < len / 2; ++j)
            {
                int64_t u = a[i + j];
                int64_t v = mod_reduce(a[i + j + len / 2] * w, Q);
                a[i + j] = mod_reduce(u + v, Q);
                a[i + j + len / 2] = mod_reduce(u - v, Q);
                w = mod_reduce(w * wlen, Q);
            }
        }
    }
}

void ntt_inverse(std::vector<int64_t> &a)
{
    int n = a.size();
    for (int len = n; len >= 2; len >>= 1)
    {
        int64_t wlen = mod_pow(NTT_INV_ROOT, (Q - 1) / len, Q);
        for (int i = 0; i < n; i += len)
        {
            int64_t w = 1;
            for (int j = 0; j < len / 2; ++j)
            {
                int64_t u = a[i + j];
                int64_t v = a[i + j + len / 2];
                a[i + j] = mod_reduce(u + v, Q);
                a[i + j + len / 2] = mod_reduce((u - v) * w, Q);
                w = mod_reduce(w * wlen, Q);
            }
        }
    }

    // Scale by 1/n
    for (int i = 0; i < n; ++i)
    {
        a[i] = mod_reduce(a[i] * N_INV, Q);
    }
}

// Polynomial operations
Polynomial poly_add(const Polynomial &a, const Polynomial &b)
{
    Polynomial result;
    for (int i = 0; i < N; ++i)
    {
        result.coeffs[i] = mod_reduce(a.coeffs[i] + b.coeffs[i], Q);
    }
    return result;
}

Polynomial poly_sub(const Polynomial &a, const Polynomial &b)
{
    Polynomial result;
    for (int i = 0; i < N; ++i)
    {
        result.coeffs[i] = mod_reduce(a.coeffs[i] - b.coeffs[i], Q);
    }
    return result;
}

Polynomial poly_mult(const Polynomial &a, const Polynomial &b)
{
    std::vector<int64_t> result(N, 0);
    int64_t q = Q;
    int64_t psi = 6;
    int64_t root = (psi * psi) % q;
    negacyclic_convolution(result.data(), a.coeffs.data(), b.coeffs.data(), N, q, root, psi);
    return Polynomial(result);
}

Polynomial poly_mult_scalar(const Polynomial &a, int64_t scalar)
{
    Polynomial result;
    for (int i = 0; i < N; ++i)
    {
        result.coeffs[i] = mod_reduce(a.coeffs[i] * scalar, Q);
    }
    return result;
}

// Generate quantum-resistant BFV keys
void generate_bfv_keys()
{
    rng.seed(time(nullptr));

    // Generate secret key: binary polynomial
    for (int i = 0; i < N; ++i)
    {
        g_secret_key.s.coeffs[i] = sample_uniform(2); // {0, 1}
    }

    // Generate public key
    // a: uniform random polynomial
    for (int i = 0; i < N; ++i)
    {
        g_public_key.a.coeffs[i] = sample_uniform(Q);
    }

    // e: error polynomial with Gaussian noise
    Polynomial e;
    for (int i = 0; i < N; ++i)
    {
        e.coeffs[i] = mod_reduce(sample_gaussian(), Q);
    }

    // b = -(a*s + e) mod Q
    Polynomial as = poly_mult(g_public_key.a, g_secret_key.s);
    Polynomial ase = poly_add(as, e);
    for (int i = 0; i < N; ++i)
    {
        g_public_key.b.coeffs[i] = mod_reduce(-ase.coeffs[i], Q);
    }
}

// BFV Encryption with provided keys
BFVCiphertext *encrypt_bfv_with_key(int plaintext, const Polynomial &a, const Polynomial &b, size_t N)
{
    printf("[BFV DEBUG] Encrypt: input=%d\n", plaintext);

    BFVCiphertext *ct = new BFVCiphertext();
    // Encode plaintext as polynomial (simple encoding)
    Polynomial m;
    m.coeffs.resize(N, 0);
    m.coeffs[0] = mod_reduce(plaintext, T);
    printf("[BFV DEBUG] m[0]=%lld\n", m.coeffs[0]);
    // Scale plaintext: Delta * m
    int64_t Delta = Q / T;
    printf("[BFV DEBUG] Delta=%lld\n", Delta);
    Polynomial scaled_m;
    scaled_m.coeffs.resize(N, 0);
    for (size_t i = 0; i < N; ++i)
    {
        scaled_m.coeffs[i] = mod_reduce(m.coeffs[i] * Delta, Q);
    }
    printf("[BFV DEBUG] scaled_m[0]=%lld\n", scaled_m.coeffs[0]);
    // Generate ephemeral keys
    Polynomial u;
    u.coeffs.resize(N, 0);
    for (size_t i = 0; i < N; ++i)
    {
        u.coeffs[i] = sample_uniform(2);
    }
    printf("[BFV DEBUG] u[0]=%lld\n", u.coeffs[0]);
    Polynomial e1, e2;
    e1.coeffs.resize(N, 0);
    e2.coeffs.resize(N, 0);
    for (size_t i = 0; i < N; ++i)
    {
        e1.coeffs[i] = mod_reduce(sample_gaussian(), Q);
        e2.coeffs[i] = mod_reduce(sample_gaussian(), Q);
    }
    printf("[BFV DEBUG] e1[0]=%lld e2[0]=%lld\n", e1.coeffs[0], e2.coeffs[0]);
    // c0 = b*u + e1 + Delta*m
    printf("[BFV DEBUG] b[0]=%lld\n", b.coeffs[0]);
    Polynomial bu = poly_mult(b, u);
    printf("[BFV DEBUG] bu[0]=%lld\n", bu.coeffs[0]);
    Polynomial bu_e1 = poly_add(bu, e1);
    ct->c0 = poly_add(bu_e1, scaled_m);
    printf("[BFV DEBUG] c0[0]=%lld\n", ct->c0.coeffs[0]);
    // c1 = a*u + e2
    printf("[BFV DEBUG] a[0]=%lld\n", a.coeffs[0]);
    Polynomial au = poly_mult(a, u);
    ct->c1 = poly_add(au, e2);
    printf("[BFV DEBUG] c1[0]=%lld\n", ct->c1.coeffs[0]);
    ct->scale = Delta;
    return ct;
}

// BFV Decryption with provided key
int decrypt_bfv_with_key(const BFVCiphertext *ct, const Polynomial &s, size_t N)
{
    printf("[BFV DEBUG] Decrypt: c0[0]=%lld c1[0]=%lld\n", ct->c0.coeffs[0], ct->c1.coeffs[0]);
    printf("[BFV DEBUG] s[0]=%lld\n", s.coeffs[0]);
    // Compute c0 + c1*s
    Polynomial c1s = poly_mult(ct->c1, s);
    printf("[BFV DEBUG] c1s[0]=%lld\n", c1s.coeffs[0]);
    Polynomial decrypted = poly_add(ct->c0, c1s);
    printf("[BFV DEBUG] decrypted[0]=%lld\n", decrypted.coeffs[0]);
    // Decode: round(coefficient / Delta) mod T
    int64_t Delta = ct->scale;
    printf("[BFV DEBUG] Delta=%lld\n", Delta);
    int64_t coeff = decrypted.coeffs[0];
    printf("[BFV DEBUG] coeff=%lld\n", coeff);
    // Handle negative coefficients
    if (coeff > Q / 2)
        coeff -= Q;
    // Round and reduce
    int64_t plaintext = mod_reduce((coeff + Delta / 2) / Delta, T);
    printf("[BFV DEBUG] plaintext(dec)=%lld\n", plaintext);
    return static_cast<int>(plaintext);
}

// Homomorphic addition
BFVCiphertext *add_bfv(const BFVCiphertext *ct1, const BFVCiphertext *ct2)
{
    BFVCiphertext *result = new BFVCiphertext();
    result->c0 = poly_add(ct1->c0, ct2->c0);
    result->c1 = poly_add(ct1->c1, ct2->c1);
    result->scale = ct1->scale; // Assuming same scale
    return result;
}

// C Interface (maintaining your original API)
extern "C"
{

    void bfv_generate_keys(char *public_key, char *private_key, size_t N)
    {
        generate_bfv_keys();
        // Serialize a, b for public key
        size_t poly_hex_len = N * 16;
        serialize_poly(g_public_key.a.coeffs.data(), N, public_key);
        serialize_poly(g_public_key.b.coeffs.data(), N, public_key + poly_hex_len);
        public_key[poly_hex_len * 2] = '\0';
        // Serialize s for private key
        serialize_poly(g_secret_key.s.coeffs.data(), N, private_key);
        private_key[poly_hex_len] = '\0';
    }

    BFVCiphertext *bfv_encrypt(int plaintext, const char *public_key, size_t N)
    {
        // Deserialize public key
        size_t poly_hex_len = N * 16;
        Polynomial a, b;
        deserialize_poly(public_key, N, a.coeffs.data());
        deserialize_poly(public_key + poly_hex_len, N, b.coeffs.data());
        // Encrypt using provided key
        return encrypt_bfv_with_key(plaintext, a, b, N);
    }

    int bfv_decrypt(const BFVCiphertext *ciphertext, const char *private_key, size_t N)
    {
        // Deserialize secret key
        Polynomial s;
        deserialize_poly(private_key, N, s.coeffs.data());
        // Decrypt using provided key
        return decrypt_bfv_with_key(ciphertext, s, N);
    }

    BFVCiphertext *bfv_add(const BFVCiphertext *ct1, const BFVCiphertext *ct2)
    {
        return add_bfv(ct1, ct2);
    }

    void bfv_free_ciphertext(BFVCiphertext *ciphertext)
    {
        delete ciphertext;
    }

    BFVCiphertext *bfv_deepcopy_ciphertext(const BFVCiphertext *ciphertext)
    {
        if (!ciphertext)
            return nullptr;
        return new BFVCiphertext(*ciphertext);
    }

    void bfv_serialize_ciphertext(const BFVCiphertext *ct, char *out, size_t N)
    {
        // Each poly: N*16+1 bytes (hex), so total: 2*N*16+2 bytes
        size_t poly_hex_len = N * 16;
        serialize_poly(ct->c0.coeffs.data(), N, out);
        serialize_poly(ct->c1.coeffs.data(), N, out + poly_hex_len);
        out[2 * poly_hex_len] = '\0';
    }

} // extern "C"