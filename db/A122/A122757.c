/*
 * A122757  Process number as a vertex through put triangular product
 *          function: m (In)-> {n-states}->m (Out) T(n,m)=m^2*g(n):
 *          g(n)=A084221[n].
 * https://oeis.org/A122757
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, uned
 * Formula:   T(n,m) = m^2*g(n), g(n) = A084221(n) (g(0)=1, g(1)=3,
 *            g(j+2)=4*g(j)); read by rows m=0,1,2,..., row m has m+1 terms
 *            T(j) = m^2*A084221(j), j=0..m
 * Range:     u8 n <= 14, u16 n <= 53, u32 n <= 53, u64 n <= 53, u128 n <= 53,
 *            big any n
 * Validated: partial, pass, 53 terms through n = 53 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A084221_a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    if (n == 1) return (seq_t)3;
    seq_t p = 1;
    for (idx_t i = 0; i < n; ++i)
        p <<= 1;
    if ((n & 1) == 0)
        return p;
    return (p >> 1) * (seq_t)3;
}

seq_t a(idx_t n)
{
    idx_t k = n - 1;
    /* largest m with m(m+1)/2 <= k, by binary search */
    idx_t lo = 0, hi = (idx_t)1 << 32;
    while (lo < hi) {
        idx_t mid = lo + (hi - lo + 1) / 2;
        /* mid <= 2^32, mid*(mid+1)/2 fits in 64 bits */
        idx_t t = (mid % 2 == 0) ? (mid / 2) * (mid + 1) : mid * ((mid + 1) / 2);
        if (t <= k) lo = mid;
        else hi = mid - 1;
    }
    idx_t m = lo;
    idx_t tri = (m % 2 == 0) ? (m / 2) * (m + 1) : m * ((m + 1) / 2);
    idx_t j = k - tri;
    return (seq_t)m * (seq_t)m * A084221_a(j);
}
