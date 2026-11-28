/*
 * A134286  Characteristic sequence for sequence A026905.
 * https://oeis.org/A134286
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy, tabf
 * Formula:   a(n) = 1 if n is a partial sum of the partition numbers A000041
 *            (n = Sum_{k=1..m} p(k)), else 0
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A134286_a_impl(idx_t n)
{
    unsigned __int128 p[400];
    unsigned __int128 sum = 0;
    unsigned __int128 target = (unsigned __int128)n;
    unsigned m;
    p[0] = 1;
    for (m = 1; m < 400; m++) {
        unsigned __int128 pos = 0, neg = 0;
        unsigned k;
        for (k = 1;; k++) {
            unsigned g1 = k * (3 * k - 1) / 2;
            unsigned g2 = k * (3 * k + 1) / 2;
            if (g1 > m) break;
            if (k & 1) {
                pos += p[m - g1];
                if (g2 <= m) pos += p[m - g2];
            } else {
                neg += p[m - g1];
                if (g2 <= m) neg += p[m - g2];
            }
        }
        p[m] = pos - neg;
        sum += p[m];
        if (sum == target) return (seq_t)1;
        if (sum > target) return (seq_t)0;
    }
    return (seq_t)0;
}

seq_t a(idx_t n)
{
    return A134286_a_impl(n);
}
