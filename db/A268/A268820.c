/*
 * A268820  Square array A(r,c): A(0,c) = c, A(r,0) = 0, A(r>=1,c>=1) =
 *          A003188(1+A006068(A(r-1,c-1))) = A268717(1+A(r-1,c-1)), read by
 *          descending antidiagonals as A(0,0), A(0,1), A(1,0), A(0,2),
 *          A(1,1), A(2,0), ...
 * https://oeis.org/A268820
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   A(0,c)=c, A(r,0)=0, A(r,c)=A003188(1+A006068(A(r-1,c-1))) for
 *            r,c>=1; read by descending antidiagonals
 * Range:     u8 n <= 8515, u16 n <= 32895, u32 n <= 32895, u64 n <= 32895,
 *            u128 n <= 32895, big any n
 * Validated: full, pass, 32896 terms through n = 32895 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A268820_gray(seq_t x)
{
    return x ^ (x >> 1);
}

static seq_t A268820_inv(seq_t n)
{
    seq_t result = n;
    seq_t shifted = n;
    while (shifted > 0) {
        shifted >>= 1;
        result ^= shifted;
    }
    return result;
}

seq_t a(idx_t n)
{
    /* find antidiagonal d with d(d+1)/2 <= n < (d+1)(d+2)/2 */
    uint64_t N = (uint64_t)n;
    uint64_t d = 0;
    {
        uint64_t lo = 0, hi = 6000000000ULL;
        while (lo < hi) {
            uint64_t mid = lo + (hi - lo + 1) / 2;
            if (mid * (mid + 1) / 2 <= N) lo = mid; else hi = mid - 1;
        }
        d = lo;
    }
    uint64_t r = N - d * (d + 1) / 2;
    uint64_t c = d - r;

    seq_t v;
    uint64_t steps;
    if (r >= c) {
        v = (seq_t)0;
        steps = c;
    } else {
        v = (seq_t)(c - r);
        steps = r;
    }
    for (uint64_t i = 0; i < steps; i++) {
        v = A268820_gray(A268820_inv(v) + 1);
    }
    return v;
}
