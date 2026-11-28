/*
 * A084183  Jacobsthal reverse-pair sequence.
 * https://oeis.org/A084183
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(0) = 0; odd n: (2^(n+1) - 1)/3; even n > 0: (2^(n-1) + 1)/3
 * Range:     u8 n <= 8, u16 n <= 16, u32 n <= 32, u64 n <= 64, u128 n <= 128,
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
    if (n == 0) return 0;
    seq_t p = 1;
    idx_t e = (n & 1) ? n + 1 : n - 1;
    for (idx_t i = 0; i < e; i++) p *= (seq_t)2;
    return div3((n & 1) ? p - (seq_t)1 : p + (seq_t)1);
}
