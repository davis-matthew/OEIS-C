/*
 * A257852  Array A read by upward antidiagonals in which the entry A(n,k) in
 *          row n and column k is defined by A(n,k) = (2^n*(6*k - 3 -
 *          2*(-1)^n) - 1)/3, n,k >= 1.
 * https://oeis.org/A257852
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   A(n,k) = (2^n (6k - 3 - 2(-1)^n) - 1)/3; antidiagonal d lists k = 1..d with n = d-k+1
 * Range:     u8 n <= 29, u16 n <= 121, u32 n <= 497, u64 n <= 2017,
 *            u128 n <= 8129, big any n
 * Validated: full, pass, 10440 terms through n = 10440 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* the division by 3 is exact: in fixed widths a multiplication by 3^-1 mod 2^128 */
static seq_t div3(seq_t x)
{
#ifdef __cplusplus
    return x / (seq_t)3;
#else
    unsigned __int128 inv3 = ((unsigned __int128)0xAAAAAAAAAAAAAAAAull << 64) | 0xAAAAAAAAAAAAAAABull;
    return (seq_t)((unsigned __int128)x * inv3);
#endif
}

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, d = 1;
    while (d * (d + 1) / 2 < N) d++;
    uint64_t k = N - d * (d - 1) / 2, n = d - k + 1;
    seq_t p = 1;
    for (uint64_t i = 0; i < n; i++) p *= (seq_t)2;
    return div3(p * (seq_t)(6 * k - 3 - ((n & 1) ? -2 : 2)) - (seq_t)1);
}
