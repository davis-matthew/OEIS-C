/*
 * A391958  First column of A391957.
 * https://oeis.org/A391958
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} (4k-2n-1)*A007814(k), the exponent of 2 in
 *            A391956(n) = Product_{k=1..n} k^(4k-2n-1)
 * Range:     u8 n <= 31, u16 n <= 4095, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    seq_t s1 = 0;  /* sum_{k<=n} k*v2(k) */
    seq_t s2 = 0;  /* sum_{k<=n} v2(k) = v2(n!) */
    for (unsigned j = 1; j < 64 && (n >> j) > 0; ++j) {
        seq_t t = (seq_t)(n >> j);
        seq_t p = (seq_t)1 << j;
        s1 += p * (t * (t + 1) / 2);
        s2 += t;
    }
    seq_t res = s1 * 4;
    res -= s2 * ((seq_t)2 * (seq_t)n + 1);
    return res;
}
