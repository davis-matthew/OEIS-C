/*
 * A181088  a(n) = A181089(2*n+1,n)/(n+2).
 * https://oeis.org/A181088
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = (A060821(2*n+1, n) + A060821(2*n+1, n+1))/(n+2), with
 *            Hermite coefficient T(r,k) = (-1)^((r-k)/2) * 2^k * r!/(k! *
 *            ((r-k)/2)!) for r-k even, else 0
 * Range:     i8 n <= 2, i16 n <= 4, i32 n <= 8, i64 n <= 14, i128 n <= 25,
 *            big any n
 * Validated: full, pass, 451 terms through n = 450 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    uint64_t r = 2 * (uint64_t)n + 1;
    uint64_t k = ((n & 1ULL) == 0) ? (uint64_t)n + 1 : (uint64_t)n;
    uint64_t m = (r - k) >> 1;
    seq_t res = (seq_t)1;
    uint64_t i;

    for (i = 1; i <= k; ++i)
        res = res * (seq_t)(r - k + i) / (seq_t)i;
    for (i = m + 1; i <= 2 * m; ++i)
        res = res * (seq_t)i;

    uint64_t d = (uint64_t)n + 2;
    uint64_t s = 0;
    while ((d & 1ULL) == 0) { d >>= 1; ++s; }
    res = res / (seq_t)d;

    for (i = s; i < k; ++i)
        res = res * (seq_t)2;

    if ((m & 1ULL) != 0)
        res = -res;
    return res;
}
