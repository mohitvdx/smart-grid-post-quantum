#ifndef BFV_POLY_SERIAL_H
#define BFV_POLY_SERIAL_H
#include <stdint.h>
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
// Serializes a polynomial of N int64_t coefficients into a hex string buffer (must be at least N*16+1 bytes)
void serialize_poly(const int64_t* coeffs, size_t N, char* out);
// Deserializes a hex string into a polynomial of N int64_t coefficients
void deserialize_poly(const char* hex, size_t N, int64_t* coeffs);
#ifdef __cplusplus
}
#endif
#endif // BFV_POLY_SERIAL_H
