/*
 * A213246  Number of nonzero elements in GF(2^n) that are 9th powers.
 * https://oeis.org/A213246
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = (2^n - 1)/gcd(2^n - 1, 9); 9 | 2^n - 1 iff 6 | n, 3 | 2^n - 1 iff 2 | n
 * Range:     u8 n <= 8, u16 n <= 16, u32 n <= 32, u64 n <= 64, u128 n <= 128,
 *            big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* exact division by an odd d: in fixed widths a multiplication by d^-1 mod 2^128 */
static seq_t div_odd(seq_t x, uint64_t d)
{
#ifdef __cplusplus
    return x / (seq_t)d;
#else
    unsigned __int128 inv = 1, D = d;
    for (int i = 0; i < 7; i++) inv *= 2 - D * inv;          /* Newton: 2, 4, ..., 128 bits */
    return (seq_t)((unsigned __int128)x * inv);
#endif
}

seq_t a(idx_t n)
{
    seq_t p = 1;
    for (idx_t i = 0; i < n; i++) p *= (seq_t)2;
    p -= (seq_t)1;
    if (n % 6 == 0) return div_odd(p, 9);
    if (n % 2 == 0) return div_odd(p, 3);
    return p;
}
