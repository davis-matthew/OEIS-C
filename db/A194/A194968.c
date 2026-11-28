/*
 * A194968  Fractalization of (1+[n/r]), where [ ]=floor, r=(1+sqrt(5))/2 (the
 *          golden ratio), and n>=1.
 * https://oeis.org/A194968
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   fractalization of s(k)=1+floor(k/phi) (A019446-like): row k
 *            (length k) is row k-1 with k inserted at position s(k); a(n) is
 *            read from the triangle by rows. Code walks back from row r
 *            through the insertions to find the value at position j
 * Range:     u8 n <= 94, u16 n <= 94, u32 n <= 94, u64 n <= 94, u128 n <= 94,
 *            big any n
 * Validated: partial, pass, 94 terms through n = 94 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <math.h>

typedef unsigned __int128 A194968_u128;

static idx_t A194968_s(idx_t k)
{
    /* 1 + floor(k/phi) = 1 + floor((floor(k*sqrt5) - k)/2) */
    A194968_u128 v = (A194968_u128)5 * k * k;
    idx_t m = (idx_t)sqrt((double)v);
    while ((A194968_u128)m * m > v) m--;
    while ((A194968_u128)(m + 1) * (m + 1) <= v) m++;
    return 1 + (m - k) / 2;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    /* row r: smallest r with r(r+1)/2 >= n */
    idx_t r = (idx_t)((sqrt(8.0 * (double)n + 1.0) - 1.0) / 2.0);
    if (r < 1) r = 1;
    while ((A194968_u128)r * (r + 1) / 2 < (A194968_u128)n) r++;
    while (r > 1 && (A194968_u128)(r - 1) * r / 2 >= (A194968_u128)n) r--;
    idx_t j = n - (idx_t)((A194968_u128)(r - 1) * r / 2);
    for (idx_t k = r; k >= 2; k--) {
        idx_t p = A194968_s(k);
        if (j == p) return (seq_t)k;
        if (j > p) j--;
    }
    return (seq_t)1;
}
