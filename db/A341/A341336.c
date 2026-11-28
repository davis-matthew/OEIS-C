/*
 * A341336  Inverse permutation to A341335.
 * https://oeis.org/A341336
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = inverse of A341335: for n with k binary digits (c_1..c_k,
 *            MSB first), a(n) has digits b_m = Sum_{d|m, m/d squarefree} c_d
 *            mod 2 (Moebius inversion over GF(2))
 * Range:     u8 n <= 255, u16 n <= 8191, u32 n <= 8191, u64 n <= 8191,
 *            u128 n <= 8191, big any n
 * Validated: full, pass, 8192 terms through n = 8191 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A341336_sqfree(idx_t j) {
    for (idx_t i = 2; i * i <= j; ++i)
        if (j % (i * i) == 0) return 0;
    return 1;
}

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)0;
    idx_t k = 0;
    idx_t tmp = n;
    while (tmp) { ++k; tmp >>= 1; }

    seq_t res = 0;
    for (idx_t d = 1; d <= k; ++d) {
        if ((n >> (k - d)) & 1) {
            for (idx_t j = 1; d * j <= k; ++j) {
                if (A341336_sqfree(j)) {
                    idx_t m = d * j;
                    res ^= ((seq_t)1 << (k - m));
                }
            }
        }
    }
    return res;
}
