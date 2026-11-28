/*
 * A023612  Convolution of Fibonacci numbers and A001950.
 * https://oeis.org/A023612
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n+1} Fibonacci(k)*A001950(n+2-k), where
 *            A001950(m) = floor(m*phi^2) = m + floor(m*phi)
 * Range:     u8 n <= 6, u16 n <= 17, u32 n <= 28, u64 n <= 28, u128 n <= 28,
 *            big any n
 * Validated: partial, pass, 29 terms through n = 28 (2026-11-21)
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
    seq_t total = 0;
    seq_t f = 1;      /* F(1) */
    seq_t fnext = 1;  /* F(2) */
    for (idx_t k = 1; k <= n + 1; k++) {
        total += f * A001950_a(n + 2 - k);
        seq_t t = f + fnext;
        f = fnext;
        fnext = t;
    }
    return total;
}
