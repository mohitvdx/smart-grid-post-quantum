#include "bfv_poly_serial.h"
#include <cstdio>
#include <cstring>
#include <stdint.h>
#include <inttypes.h>

void serialize_poly(const int64_t* coeffs, size_t N, char* out) {
    char* p = out;
    for (size_t i = 0; i < N; ++i) {
        // Each int64_t to 16 hex chars
        sprintf(p, "%016" PRIx64, (uint64_t)coeffs[i]);
        p += 16;
    }
    *p = '\0';
}

void deserialize_poly(const char* hex, size_t N, int64_t* coeffs) {
    char buf[17];
    buf[16] = '\0';
    for (size_t i = 0; i < N; ++i) {
        memcpy(buf, hex + i * 16, 16);
        uint64_t val = 0;
        sscanf(buf, "%16" SCNx64, &val);
        coeffs[i] = (int64_t)val;
    }
}
