/*
 * A379221  Square array A(n, k) = A048720(A065621(sigma((2n-1)^2)),
 *          sigma((2k-1)^2)), read by falling antidiagonals, (1,1), (1,2),
 *          (2,1), (1,3), (2,2), (3,1), etc.
 * https://oeis.org/A379221
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   A(n,k) = A048720(A065621(sigma((2n-1)^2)), sigma((2k-1)^2)),
 *            read by antidiagonals; carryless product over GF(2)[X]
 * Range:     u8 n <= 7, u16 n <= 83, u32 n <= 10440, u64 n <= 10440,
 *            u128 n <= 10440, big any n
 * Validated: full, pass, 10440 terms through n = 10440 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* sigma((2m-1)^2) */
static seq_t sig_odd_sq(idx_t m)
{
    idx_t t = 2 * m - 1;
    seq_t result = 1;
    for (idx_t i = 3; i <= t / i; i += 2) {
        if (t % i == 0) {
            idx_t e = 0;
            while (t % i == 0) { ++e; t /= i; }
            seq_t p = (seq_t)i;
            seq_t pw = 1;
            for (idx_t k = 0; k < 2 * e + 1; ++k) pw *= p;
            result *= (pw - 1) / (p - 1);
        }
    }
    if (t > 1) {
        seq_t p = (seq_t)t;
        result *= (seq_t)1 + p + p * p;
    }
    return result;
}

static seq_t rev_alt(seq_t n)
{
    seq_t low = n & (~n + 1);
    return n ^ ((n - low) << 1);
}

static seq_t gf2_mul_379221(seq_t x, seq_t y)
{
    seq_t result = 0;
    while (y != 0) {
        if ((y & 1) != 0) result ^= x;
        x <<= 1;
        y >>= 1;
    }
    return result;
}

seq_t a(idx_t n)
{
    idx_t lo = 1, hi = 6200000000ULL;
    while (lo < hi) {
        idx_t mid = lo + (hi - lo) / 2;
        unsigned __int128 t = ((unsigned __int128)mid * (mid + 1)) / 2;
        if (t >= n) hi = mid; else lo = mid + 1;
    }
    idx_t d = lo;
    idx_t before = (idx_t)(((unsigned __int128)d * (d - 1)) / 2);
    idx_t r = n - before;
    idx_t c = d + 1 - r;

    seq_t x = rev_alt(sig_odd_sq(r));
    seq_t y = sig_odd_sq(c);
    return gf2_mul_379221(x, y);
}
