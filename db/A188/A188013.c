/*
 * A188013  Positions of 1 in A188011; complement of A188012.
 * https://oeis.org/A188013
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n + c, where c = #{m>=0 : 3*floor(m*phi)+m+2 < n},
 *            phi=(1+sqrt(5))/2; i.e. n-th non-member of
 *            A188012(m+1)=3*floor(m*phi)+2*m+3 (binary search)
 * Range:     u8 n <= 34, u16 n <= 92, u32 n <= 92, u64 n <= 92, u128 n <= 92,
 *            big any n
 * Validated: partial, pass, 92 terms through n = 92 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t A188013_isqrt(seq_t x)
{
    if (x < 2) return x;
    seq_t lo = 1, hi = x;
    while (lo < hi) {
        seq_t mid = lo + (hi - lo + 1) / 2;
        if (mid <= x / mid) lo = mid;
        else hi = mid - 1;
    }
    return lo;
}

/* g(m) = (A188012 member with 0-based index m) - 1 - m = 3*floor(m*phi) + m + 2 */
static seq_t A188013_g(seq_t m)
{
    seq_t s = A188013_isqrt((seq_t)5 * m * m);
    seq_t f = (m + s) / 2;
    return (seq_t)3 * f + m + 2;
}

seq_t a(idx_t n)
{
    seq_t N = (seq_t)n;
    seq_t lo = 0, hi = N;   /* first m with g(m) >= N; g(N) >= N+2 */
    while (lo < hi) {
        seq_t mid = lo + (hi - lo) / 2;
        if (A188013_g(mid) >= N) hi = mid;
        else lo = mid + 1;
    }
    return N + lo;
}
