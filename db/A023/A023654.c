/*
 * A023654  Convolution of (F(2), F(3), F(4), ...) and A001950.
 * https://oeis.org/A023654
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} F(k+1)*A001950(n+1-k), where A001950(m) = m
 *            + floor(m*phi)
 * Range:     u8 n <= 6, u16 n <= 17, u32 n <= 28, u64 n <= 28, u128 n <= 28,
 *            big any n
 * Validated: partial, pass, 28 terms through n = 28 (2026-11-21)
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
    seq_t f = 1, g = 2; /* f = F(k+1), g = F(k+2) */
    for (idx_t k = 1; k <= n; k++) {
        sum += f * A001950_a(n + 1 - k);
        seq_t t = f + g;
        f = g;
        g = t;
    }
    return sum;
}
