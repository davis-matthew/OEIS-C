/*
 * A140398  Numbers n such that A140397(n) = 0.
 * https://oeis.org/A140398
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with A140397(m) = 0, where A140397(m) =
 *            floor(3*phi*m) - 3*floor(phi*m), phi = (1+sqrt(5))/2; found by a
 *            linear search over m, using integer square roots
 * Range:     u8 n <= 1, u16 n <= 13, u32 n <= 61, u64 n <= 61, u128 n <= 61,
 *            big any n
 * Validated: partial, pass, 61 terms through n = 61 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>

static seq_t A140398_isqrt(seq_t x)
{
    seq_t lo = 0;
    seq_t hi = x;
    while (lo < hi) {
        seq_t mid = (lo + hi + 1) >> 1;
        if (mid > 0 && mid > x / mid) {
            hi = mid - 1;
        } else {
            if (mid * mid <= x)
                lo = mid;
            else
                hi = mid - 1;
        }
    }
    return lo;
}

static seq_t A140398_A140397(idx_t n)
{
    seq_t kn = (seq_t)n;
    seq_t s5  = A140398_isqrt((seq_t)5 * kn * kn);
    seq_t fp  = (kn + s5) / 2;
    seq_t s45 = A140398_isqrt((seq_t)45 * kn * kn);
    seq_t fp3 = (3 * kn + s45) / 2;
    return fp3 - 3 * fp;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t m = 0;
    while (count < n) {
        m++;
        if (A140398_A140397(m) == 0)
            count++;
    }
    return (seq_t)m;
}
