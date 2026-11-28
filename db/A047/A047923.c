/*
 * A047923  Main diagonal of array in A038150.
 * https://oeis.org/A047923
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, nice, easy
 * Formula:   a(n) = F(2n)*(n+1) + F(2n+1)*A026351(n), A026351(n) =
 *            floor(n*phi)+1
 * Range:     u8 n <= 3, u16 n <= 8, u32 n <= 19, u64 n <= 24, u128 n <= 24,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 24 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t A026351_isqrt_seq(seq_t v)
{
    seq_t lo = 0, hi = v;
    while (lo <= hi) {
        seq_t mid = lo + ((hi - lo) >> 1);
        seq_t sq  = mid * mid;
        if (sq == v) return mid;
        if (sq < v) {
            lo = mid + 1;
        } else {
            if (mid == 0) return 0;
            hi = mid - 1;
        }
    }
    return hi;
}

static seq_t A026351_a(idx_t n)
{
    seq_t nseq = (seq_t)n;
    seq_t t = nseq * nseq;
    t *= (seq_t)5;
    seq_t s = A026351_isqrt_seq(t);
    seq_t floor_nphi = (nseq + s) / 2;
    return floor_nphi + (seq_t)1;
}

seq_t a(idx_t n)
{
    /* iterate Fibonacci pair to (F(2n), F(2n+1)) */
    seq_t f0 = 0, f1 = 1;
    idx_t steps = 2 * n;
    idx_t i;
    for (i = 0; i < steps; i++) {
        seq_t t = f0 + f1;
        f0 = f1;
        f1 = t;
    }
    return f0 * ((seq_t)n + (seq_t)1) + f1 * A026351_a(n);
}
