/*
 * A140400  Numbers n such that A140397(n) = 2.
 * https://oeis.org/A140400
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 such that A140397(k) = 2, where A140397(k) =
 *            floor(3*phi*k) - 3*floor(phi*k); computed by a linear scan
 * Range:     u8 none, u16 n <= 12, u32 n <= 59, u64 n <= 59, u128 n <= 59,
 *            big any n
 * Validated: partial, pass, 59 terms through n = 59 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>

static seq_t A140400_isqrt(seq_t x, seq_t hi)
{
    seq_t lo = 0;
    while (lo < hi) {
        seq_t mid = (lo + hi + 1) >> 1;
        if (mid > x / mid) {
            hi = mid - 1;
        } else {
            lo = mid;
        }
    }
    return lo;
}

static seq_t A140397_a(idx_t k)
{
    seq_t kn = (seq_t)k;
    seq_t s5 = A140400_isqrt((seq_t)5 * kn * kn, 3 * kn);
    seq_t fp = (kn + s5) / 2;
    seq_t s45 = A140400_isqrt((seq_t)45 * kn * kn, 7 * kn);
    seq_t fp3 = (3 * kn + s45) / 2;
    return fp3 - 3 * fp;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t k = 0;
    while (count < n) {
        k++;
        if (A140397_a(k) == 2)
            count++;
    }
    return (seq_t)k;
}
