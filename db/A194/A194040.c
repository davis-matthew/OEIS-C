/*
 * A194040  Inverse permutation to A194038; contains every positive integer
 *          exactly once.
 * https://oeis.org/A194040
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of n in A194038 (array T(i,j) read by
 *            antidiagonals, a(n) = (d-1)*d/2 + i with d = i+j-1, where T(i,j)
 *            = n); T(1,j)=(j^2+3j-2)/2, T(2,j)=(j^2+3j)/2,
 *            T(i,j)=i(i+1)/2-3+(j-1)(i-1)+j(j-1)/2 for i>=3; found by search
 *            over rows i with binary search on j
 * Range:     u8 n <= 62, u16 n <= 62, u32 n <= 62, u64 n <= 62, u128 n <= 62,
 *            big any n
 * Validated: partial, pass, 62 terms through n = 62 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A194040_T(seq_t i, seq_t j)
{
    if (i == 1) return (j * j + 3 * j - 2) / 2;
    if (i == 2) return (j * j + 3 * j) / 2;
    return i * (i + 1) / 2 - 3 + (j - 1) * (i - 1) + j * (j - 1) / 2;
}

seq_t a(idx_t n)
{
    seq_t m = (seq_t)n;
    seq_t hi = 1;
    while (hi * hi <= 2 * m + 4) hi++;
    for (seq_t i = 1; A194040_T(i, 1) <= m; i++) {
        seq_t lo = 1, h = hi;
        while (lo < h) {
            seq_t mid = lo + (h - lo) / 2;
            if (A194040_T(i, mid) < m) lo = mid + 1;
            else h = mid;
        }
        if (A194040_T(i, lo) == m) {
            seq_t d = i + lo - 1;
            return (d - 1) * d / 2 + i;
        }
    }
    return 0;
}
