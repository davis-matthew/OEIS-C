/*
 * A188087  Positions of 0 in A188086; complement of A188088.
 * https://oeis.org/A188087
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least m with #{k<=m : A188086(k)=0} = n, where A188086(k)
 *            = floor((k+3)*sqrt(3)) - floor(k*sqrt(3)) - 5; the count
 *            telescopes, so binary search on m
 * Range:     u8 n <= 6, u16 n <= 91, u32 n <= 91, u64 n <= 91, u128 n <= 91,
 *            big any n
 * Validated: partial, pass, 91 terms through n = 91 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A188087_isqrt(seq_t x)
{
    seq_t lo = 0, hi = 1;
    while (hi * hi <= x) hi <<= 1;
    while (hi - lo > 1) {
        seq_t mid = lo + (hi - lo) / 2;
        if (mid * mid <= x) lo = mid; else hi = mid;
    }
    return lo;
}

static seq_t A188087_f(seq_t k)
{
    return A188087_isqrt((seq_t)3 * k * k);
}

/* number of zeros of A188086 among indices 1..m */
static seq_t A188087_zeros(seq_t m)
{
    seq_t s = A188087_f(m + 1) + A188087_f(m + 2) + A188087_f(m + 3);
    seq_t ones = s - ((seq_t)9 + (seq_t)5 * m);
    return m - ones;
}

seq_t a(idx_t n)
{
    seq_t target = (seq_t)n;
    seq_t lo = 1, hi = (seq_t)2 * target + 10;
    while (lo < hi) {
        seq_t mid = lo + (hi - lo) / 2;
        if (A188087_zeros(mid) >= target) hi = mid;
        else lo = mid + 1;
    }
    return lo;
}
