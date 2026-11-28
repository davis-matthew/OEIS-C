/*
 * A087463  Generalized multiplicative Jacobsthal sequence.
 * https://oeis.org/A087463
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = 0 if 3 | n; else (2^n + 1)/3 for odd n, (2^n - 1)/3 for even n
 * Range:     u8 n <= 9, u16 n <= 18, u32 n <= 33, u64 n <= 66, u128 n <= 129,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* exact division by 3: in fixed widths, multiplication by 3^-1 mod 2^128 */
static seq_t div3(seq_t x)
{
#ifdef __cplusplus
    return x / (seq_t)3;
#else
    unsigned __int128 inv3 = ((unsigned __int128)0xAAAAAAAAAAAAAAAAull << 64) | 0xAAAAAAAAAAAAAAABull;
    return (seq_t)((unsigned __int128)x * inv3);
#endif
}

seq_t a(idx_t n)
{
    if (n % 3 == 0) return 0;
    seq_t p = 1;
    for (idx_t i = 0; i < n; i++) p *= (seq_t)2;
    return div3((n & 1) ? p + (seq_t)1 : p - (seq_t)1);
}
