/*
 * A135090  Array read by antidiagonals: T(n, k) = Knuth's Fibonacci (or
 *          circle) product of n and k ("n o k"), n >= 0, k >= 0.
 * https://oeis.org/A135090
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = 3*n*k - n*h(k) - k*h(n), h(m) = A060144(m+1) =
 *            floor((m+1)/phi^2); a(n) reads T by antidiagonals, a(0)=T(0,0)=0
 * Range:     u8 n <= 261, u16 n <= 11324, u32 n <= 11324, u64 n <= 11324,
 *            u128 n <= 11324, big any n
 * Validated: full, pass, 11325 terms through n = 11324 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A135090_isqrt(unsigned __int128 val, uint64_t hi)
{
    uint64_t lo = 0, best = 0;
    while (lo <= hi) {
        uint64_t mid = lo + ((hi - lo) >> 1);
        unsigned __int128 sq = (unsigned __int128)mid * mid;
        if (sq <= val) { best = mid; lo = mid + 1; }
        else { if (mid == 0) break; hi = mid - 1; }
    }
    return best;
}

/* h(m) = floor((m+1)/phi^2), exact */
static uint64_t A135090_h(uint64_t m)
{
    uint64_t x = m + 1;
    unsigned __int128 val = (unsigned __int128)5 * x * x;
    uint64_t s = A135090_isqrt(val, 3 * x + 1);
    if ((unsigned __int128)s * s < val) s++;
    return (3 * x - s) >> 1;
}

seq_t a(idx_t n)
{
    /* find d: largest d with d(d+1)/2 <= n */
    uint64_t lo = 0, hi = 6000000000ULL, d = 0;
    while (lo <= hi) {
        uint64_t mid = lo + ((hi - lo) >> 1);
        unsigned __int128 t = (unsigned __int128)mid * (mid + 1) / 2;
        if (t <= (unsigned __int128)n) { d = mid; lo = mid + 1; }
        else hi = mid - 1;
    }
    uint64_t start = (uint64_t)((unsigned __int128)d * (d + 1) / 2);
    uint64_t p = (uint64_t)n - start;
    uint64_t i = p, j = d - p;

    seq_t is = (seq_t)i, js = (seq_t)j;
    seq_t hi_ = (seq_t)A135090_h(i), hj = (seq_t)A135090_h(j);
    seq_t r = (seq_t)3 * is * js;
    r -= is * hj;
    r -= js * hi_;
    return r;
}
