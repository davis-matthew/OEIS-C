/*
 * A374818  Inverse permutation to A374817.
 * https://oeis.org/A374818
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(m) = position of m in A374817 = sum_{k<n} A000005(k) + rank of
 *            m among {(s-2)(s-1)/2 + d : d | n, s = d + n/d}, where m =
 *            (s-2)(s-1)/2 + i, n = i*(s-i)
 * Range:     u8 n <= 111, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A374818_isqrt(uint64_t x)
{
    uint64_t r = 0, b = (uint64_t)1 << 31;
    while (b) {
        uint64_t t = r + b;
        if (t * t <= x) r = t;
        b >>= 1;
    }
    return r;
}

static uint64_t A374818_pos(uint64_t d, uint64_t n)
{
    uint64_t s = d + n / d;
    return (s - 2) * (s - 1) / 2 + d;
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n, t, i, j, N, x, r, k, total, rank;
    if (m == 0) return (seq_t)0;
    /* t = largest with t(t+1)/2 < m */
    t = A374818_isqrt(2 * m);
    while (t > 0 && t * (t + 1) / 2 >= m) t--;
    while ((t + 1) * (t + 2) / 2 < m) t++;
    i = m - t * (t + 1) / 2;
    j = (t + 2) - i;
    N = i * j;
    /* sum of tau(k) for k < N */
    x = N - 1;
    total = 0;
    if (x > 0) {
        r = A374818_isqrt(x);
        for (k = 1; k <= r; k++) total += x / k;
        total = 2 * total - r * r;
    }
    /* rank of m within row N */
    rank = 0;
    for (k = 1; k <= N / k; k++) {
        if (N % k == 0) {
            if (A374818_pos(k, N) <= m) rank++;
            if (k != N / k && A374818_pos(N / k, N) <= m) rank++;
        }
    }
    return (seq_t)(total + rank);
}
