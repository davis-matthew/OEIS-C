/*
 * A218017  Triangle, read by rows, where T(n,k) = k!*C(n, k)*7^(n-k) for
 *          n>=0, k=0..n.
 * https://oeis.org/A218017
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl, easy
 * Formula:   T(n,k) = 7^(n-k) n!/(n-k)! (products only)
 * Range:     u8 n <= 5, u16 n <= 20, u32 n <= 67, u64 n <= 201, u128 n <= 582,
 *            big any n
 * Validated: full, pass, 5151 terms through n = 5150 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, n = 0;
    while ((n + 1) * (n + 2) / 2 <= N) n++;
    uint64_t k = N - n * (n + 1) / 2;              /* row n >= 0, k = 0..n */
    seq_t v = 1;
    for (uint64_t i = n - k + 1; i <= n; i++) v *= (seq_t)i;
    for (uint64_t i = 0; i < n - k; i++) v *= (seq_t)7;
    return v;
}
