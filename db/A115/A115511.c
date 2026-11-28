/*
 * A115511  Inverse permutation to sequence A115510.
 * https://oeis.org/A115511
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   inverse of A115510. a(1)=1, a(2)=3, a(3)=2, a(4)=5, a(5)=6,
 *            a(6)=4; for n>=7, a(n)=n+1 if n is a power of 2, a(n)=n-1 if n-1
 *            is a power of 2, else a(n)=n
 * Range:     u8 n <= 72, u16 n <= 72, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 72 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>

static inline bool A115511_pow2(idx_t x)
{
    return x != 0 && (x & (x - 1)) == 0;
}

seq_t a(idx_t n)
{
    if (n == 1) return (seq_t)1;
    if (n == 2) return (seq_t)3;
    if (n == 3) return (seq_t)2;
    if (n == 4) return (seq_t)5;
    if (n == 5) return (seq_t)6;
    if (n == 6) return (seq_t)4;

    if (A115511_pow2(n))
        return (seq_t)n + 1;
    if (A115511_pow2(n - 1))
        return (seq_t)n - 1;
    return (seq_t)n;
}
