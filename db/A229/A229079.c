/*
 * A229079  Number A(n,k) of ascending runs in {1,...,k}^n; square array
 *          A(n,k), n>=0, k>=0, read by antidiagonals.
 * https://oeis.org/A229079
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   A(n,k) = k^(n-1) ((n+1)k + n - 1)/2 (n > 0), A(0,k) = 0; antidiagonal d lists
 *            A(d-k, k) for k = d..0 (the halving falls on an even factor: products only)
 * Range:     u8 n <= 38, u16 n <= 72, u32 n <= 180, u64 n <= 451,
 *            u128 n <= 1158, big any n
 * Validated: full, pass, 10011 terms through n = 10010 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, d = 0;
    while ((d + 1) * (d + 2) / 2 <= N) d++;
    uint64_t k = d - (N - d * (d + 1) / 2), n = d - k;
    if (n == 0 || k == 0) return 0;
    uint64_t lin = (n + 1) * k + n - 1;
    seq_t v = 1;
    if (k & 1) {                                   /* k odd: lin is even */
        for (uint64_t i = 1; i < n; i++) v *= (seq_t)k;
        return v * (seq_t)(lin / 2);
    }
    if (n == 1) return (seq_t)k;                   /* k^0 (2k)/2 */
    v = (seq_t)(k / 2);                            /* k even: halve one factor k */
    for (uint64_t i = 2; i < n; i++) v *= (seq_t)k;
    return v * (seq_t)lin;
}
