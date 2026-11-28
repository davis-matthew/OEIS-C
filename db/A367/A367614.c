/*
 * A367614  a(n) is the unique k such that n is the comma-successor of k, or
 *          -1 if k does not exist.
 * https://oeis.org/A367614
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, base
 * Formula:   a(n) = the k with A367338(k) = n (searching k = n - 10*x -
 *            msd(n), x = 0..9), else -1
 * Range:     i8 n <= 127, i16 n <= 10000, i32 n <= 10000, i64 n <= 10000,
 *            i128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>

static seq_t A367614_fwd(seq_t n_val)
{
    seq_t x = n_val % 10;
    for (seq_t y = 1; y <= 9; ++y) {
        seq_t m = n_val + 10 * x + y;
        seq_t t = m;
        while (t >= 10)
            t /= 10;
        if (t == y)
            return m;
    }
    return (seq_t)-1;
}

seq_t a(idx_t n)
{
    seq_t nv = (seq_t)n;
    seq_t y = nv;
    while (y >= 10)
        y /= 10;
    for (int x = 0; x <= 9; ++x) {
        seq_t k = nv - 10 * x - y;
        if (k < 1)
            continue;
        if (k % 10 != x)
            continue;
        if (A367614_fwd(k) == nv)
            return k;
    }
    return (seq_t)-1;
}
