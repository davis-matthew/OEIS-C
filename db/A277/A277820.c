/*
 * A277820  Square array: A(r,1) = A065621(r); for c > 1, A(r,c) =
 *          A048724(A(r,c-1)), read by descending antidiagonals as A(1,1),
 *          A(1,2), A(2,1), A(1,3), A(2,2), A(3,1), etc.
 * https://oeis.org/A277820
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl, base
 * Formula:   A(r,1) = A065621(r), A(r,c) = A048724(A(r,c-1)); a(n) = A(k,
 *            d+1-k) with d the antidiagonal containing n and k = n - d(d-1)/2
 * Range:     u8 n <= 36, u16 n <= 136, u32 n <= 528, u64 n <= 2080,
 *            u128 n <= 3321, big any n
 * Validated: full, pass, 3321 terms through n = 3321 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <math.h>

seq_t a(idx_t n)
{
    /* find d: smallest d with d(d+1)/2 >= n */
    uint64_t d = (uint64_t)(sqrt(2.0 * (double)n));
    if (d < 1) d = 1;
    while (d > 1 && (d - 1) * d / 2 >= (uint64_t)n) d--;
    while (d * (d + 1) / 2 < (uint64_t)n) d++;

    uint64_t k = (uint64_t)n - d * (d - 1) / 2; /* row, 1..d */
    uint64_t c = d + 1 - k;                      /* column */

    /* A065621(k) */
    seq_t m = (seq_t)k;
    seq_t low = (seq_t)(k & (~k + 1));
    seq_t r = m ^ ((m - low) << 1);

    /* apply A048724 (c-1) times */
    for (uint64_t i = 1; i < c; i++) r = r ^ (r << 1);
    return r;
}
