/*
 * A282123  Decimal representation of the x-axis, from the left edge to the
 *          origin, of the n-th stage of growth of the two-dimensional
 *          cellular automaton defined by "Rule 430", based on the 5-celled
 *          von Neumann neighborhood.
 * https://oeis.org/A282123
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   odd n: 2^(n+1) - 1; even n: (5 * 2^n - 2)/3
 * Range:     u8 n <= 7, u16 n <= 15, u32 n <= 31, u64 n <= 63, u128 n <= 126,
 *            big any n
 * Validated: full, pass, 127 terms through n = 126 (2026-11-25)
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

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    seq_t p = 1;
    for (uint64_t i = 0; i < ((N & 1) ? N + 1 : N); i++) p *= (seq_t)2;
    return (N & 1) ? p - (seq_t)1 : div3((seq_t)5 * p - (seq_t)2);
}
