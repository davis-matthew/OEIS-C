/*
 * A227834  2^a(n) is the highest power of 2 dividing A000930(n).
 * https://oeis.org/A227834
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 2-adic valuation of A000930(n), where A000930(n) =
 *            A000930(n-1) + A000930(n-3), A000930(0) = A000930(1) =
 *            A000930(2) = 1 (recurrence computed mod 2^128)
 * Range:     u8 n <= 5000, u16 n <= 5000, u32 n <= 5000, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 5001 terms through n = 5000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

typedef unsigned __int128 u128_t227834;

seq_t a(idx_t n) {
    u128_t227834 x0 = 1, x1 = 1, x2 = 1; /* A000930(i), A000930(i+1), A000930(i+2) */
    for (idx_t i = 0; i < n; i++) {
        u128_t227834 nx = x2 + x0;
        x0 = x1;
        x1 = x2;
        x2 = nx;
    }
    u128_t227834 v = x0;
    if (v == 0) return (seq_t)128;
    unsigned c = 0;
    while ((v & 1) == 0) {
        v >>= 1;
        c++;
    }
    return (seq_t)c;
}
