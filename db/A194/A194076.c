/*
 * A194076  Inverse permutation to A194075; every positive integer occurs
 *          exactly once.
 * https://oeis.org/A194076
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = m where A194075(m) = n (inverse permutation). Write (n-1)
 *            = 3q + r, find (k,j) with q = S(j-1) + k*(j+k+1), S(m) =
 *            ceil(m/2)*(floor(m/2)+1), row i = 3k+1+r, d = i+j-1, a(n) =
 *            d(d-1)/2 + i
 * Range:     u8 n <= 69, u16 n <= 69, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 69 terms through n = 69 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A194076_S(seq_t m)
{
    return ((m + 1) / 2) * (m / 2 + 1);
}

seq_t a(idx_t n)
{
    seq_t v = (seq_t)n;
    seq_t q = (v - 1) / 3;
    seq_t r = (v - 1) % 3;
    for (seq_t j = 1;; ++j) {
        seq_t s = A194076_S(j - 1);
        if (s > q) break;
        seq_t t = q - s;
        /* largest k with k*(j+k+1) <= t */
        seq_t lo = 0, hi = t;
        while (lo < hi) {
            seq_t mid = lo + (hi - lo + 1) / 2;
            if (mid <= t / (j + mid + 1)) lo = mid;
            else hi = mid - 1;
        }
        if (lo * (j + lo + 1) == t) {
            seq_t i = 3 * lo + 1 + r;
            seq_t d = i + j - 1;
            return d * (d - 1) / 2 + i;
        }
    }
    return 0;
}
