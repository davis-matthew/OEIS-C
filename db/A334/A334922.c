/*
 * A334922  Square array T(n,k) = ((3/2)*n*k + (1/2)*A319929(n,k))/2, n >= 1,
 *          k >= 1, read by antidiagonals.
 * https://oeis.org/A334922
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = 3*floor(n/2)*floor(k/2) + A319929(n,k), read by
 *            antidiagonals; A319929(n,k) = n+k-1 (both odd), n (n even, k
 *            odd), k (n odd, k even), 0 (both even)
 * Range:     u8 n <= 465, u16 n <= 465, u32 n <= 465, u64 n <= 465,
 *            u128 n <= 465, big any n
 * Validated: full, pass, 465 terms through n = 465 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A334922_diag(idx_t n)
{
    idx_t lo = 1, hi = 1;
    while ((unsigned __int128)hi * (hi + 1) / 2 < n)
        hi <<= 1;
    while (lo < hi) {
        idx_t mid = lo + (hi - lo) / 2;
        if ((unsigned __int128)mid * (mid + 1) / 2 >= n)
            hi = mid;
        else
            lo = mid + 1;
    }
    return lo;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    idx_t d = A334922_diag(n);
    idx_t prev = (idx_t)((unsigned __int128)(d - 1) * d / 2);
    idx_t i = n - prev;          /* row, 1..d */
    idx_t j = d - i + 1;         /* column */

    seq_t r = (seq_t)3 * (seq_t)(i / 2) * (seq_t)(j / 2);
    if (i & 1) {
        if (j & 1)
            r += (seq_t)i + (seq_t)j - (seq_t)1;
        else
            r += (seq_t)j;
    } else {
        if (j & 1)
            r += (seq_t)i;
    }
    return r;
}
