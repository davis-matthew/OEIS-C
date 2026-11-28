/*
 * A392136  Fourth column of A391957.
 * https://oeis.org/A392136
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 4*Sum_{k=1..n} k*v_7(k) - (2n+1)*v_7(n!), the exponent of
 *            7 in A391956(n) = Product_{k=1..n} k^(4k-2n-1)
 * Range:     u8 n <= 97, u16 n <= 9603, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t ws = 0;     /* sum_{k<=n} k*v_7(k) */
    seq_t fe = 0;     /* v_7(n!) */
    idx_t p = 7;
    while (p <= n) {
        idx_t t = n / p;
        seq_t tt = (seq_t)t;
        ws += (seq_t)p * (tt * (tt + 1) / 2);
        fe += tt;
        if (p > n / 7) break;
        p *= 7;
    }
    seq_t lhs = ws * 4;
    seq_t rhs = ((seq_t)n * 2 + 1) * fe;
    return lhs - rhs;
}
