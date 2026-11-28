/*
 * A213245  Number of nonzero elements in GF(2^n) that are 7th powers.
 * https://oeis.org/A213245
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = (2^n - 1)/gcd(2^n - 1, 7); 7 | 2^n - 1 iff 3 | n
 * Range:     u8 n <= 9, u16 n <= 16, u32 n <= 33, u64 n <= 64, u128 n <= 129,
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
    return (n % 3 == 0) ? div_odd(p, 7) : p;
}
