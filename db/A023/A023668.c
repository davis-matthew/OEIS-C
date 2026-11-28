/*
 * A023668  Convolution of A001950 and A023533.
 * https://oeis.org/A023668
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{j=1..n} A001950(j)*A023533(n-j+1) = Sum_{m>=1,
 *            m(m+1)(m+2)/6 <= n} A001950(n - m(m+1)(m+2)/6 + 1)
 * Range:     u8 n <= 32, u16 n <= 1693, u32 n <= 5000, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 5000 terms through n = 5000 (2026-11-26)
 * Helpers:   isqrt_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_u128.h"

static seq_t A001950_a(idx_t n) {
    unsigned __int128 m = (unsigned __int128)n;
    unsigned __int128 s = isqrt_u128(5 * m * m);
    uint64_t lower = (uint64_t)((m + s) / 2);
    return (seq_t)n + (seq_t)lower;
}

seq_t a(idx_t n) {
    seq_t sum = 0;
    for (unsigned __int128 m = 1;; m++) {
        unsigned __int128 t = m * (m + 1) * (m + 2) / 6;
        if (t > (unsigned __int128)n) break;
        sum += A001950_a((idx_t)((unsigned __int128)n - t + 1));
    }
    return sum;
}
