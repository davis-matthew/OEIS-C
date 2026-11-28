/*
 * A287727  Positions of 1 in A287725; complement of A287726.
 * https://oeis.org/A287727
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = n-th positive integer not of the form floor(k*phi)+3k-2
 *            (A287726), phi=(1+sqrt(5))/2; found by counting zeros near
 *            n*(15-sqrt(5))/10
 * Range:     u8 n <= 22, u16 n <= 389, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A287727_isqrt(seq_t x)
{
    seq_t lo = 0, hi = 1;
    while (hi * hi <= x) hi <<= 1;
    while (lo < hi) {
        seq_t mid = (lo + hi) >> 1;
        if (mid * mid <= x) lo = mid + 1; else hi = mid;
    }
    return lo - 1;
}

/* A287726(k) */
static seq_t A287727_z(seq_t k)
{
    seq_t s = A287727_isqrt(5 * k * k);
    return (k + s) / 2 + 3 * k - 2;
}

/* number of k>=1 with z(k) <= m */
static seq_t A287727_zeros(seq_t m)
{
    seq_t lo = 0, hi = (m + 2) / 4 + 1;  /* answer in [lo,hi] */
    while (lo < hi) {
        seq_t mid = (lo + hi + 1) / 2;
        if (A287727_z(mid) <= m) lo = mid; else hi = mid - 1;
    }
    return lo;
}

static seq_t A287727_ones(seq_t m)
{
    return m - A287727_zeros(m);
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    seq_t N = (seq_t)n;
    seq_t s = A287727_isqrt(5 * N * N);
    seq_t m = (15 * N - s) / 10;
    if (m < 1) m = 1;
    while (A287727_ones(m) < N) m++;
    while (m > 1 && A287727_ones(m - 1) >= N) m--;
    return m;
}
