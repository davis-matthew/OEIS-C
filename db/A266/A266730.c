/*
 * A266730  Appears to be an erroneous version of A000066.
 * https://oeis.org/A266730
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = M(n) + e(n), M(2k) = 2^(k+1) - 2, M(2k+1) = 3*2^k - 2
 *            (Moore bound); e(n) = 0, 0, 0, 0, 2, 0, 12, 8, 22, 0 for n =
 *            3..12 (A000066 with an erroneous a(11) = 116)
 * Range:     u8 n <= 11, u16 n <= 11, u32 n <= 11, u64 n <= 11, u128 n <= 11,
 *            big any n
 * Validated: partial, pass, 9 terms through n = 11 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A266730_moore_bound(idx_t g)
{
    seq_t p = 1;
    idx_t i, k;
    if (g % 2 == 0) {
        k = g / 2;
        for (i = 0; i < k + 1; i++)
            p *= 2;
        return p - 2;
    }
    k = (g - 1) / 2;
    for (i = 0; i < k; i++)
        p *= 2;
    return p * 3 - 2;
}

static const int A266730_excess[10] = {
    0, 0, 0, 0, 2, 0, 12, 8, 22, 0
};

seq_t a(idx_t n)
{
    seq_t m;
    if (n < 3)
        return 0;
    m = A266730_moore_bound(n);
    if (n <= 12)
        m += (seq_t)A266730_excess[n - 3];
    return m;
}
