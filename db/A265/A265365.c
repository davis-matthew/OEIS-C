/*
 * A265365  Permutation of nonnegative integers: a(n) = A264978(A263273(n)).
 * https://oeis.org/A265365
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A264978(A263273(n)), where A263273(m) is the bijective
 *            base-3 reversal of m and A264978(m) = A263273(8*m)/8
 * Range:     u8 n <= 28, u16 n <= 6561, u32 n <= 6561, u64 n <= 6561,
 *            u128 n <= 6561, big any n
 * Validated: full, pass, 6562 terms through n = 6561 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A265365_rev3(seq_t n)
{
    if (n == 0)
        return 0;
    seq_t temp = n;
    seq_t p3 = 1;
    while ((temp % 3) == 0) {
        temp /= 3;
        p3 *= 3;
    }
    seq_t rev = 0;
    while (temp > 0) {
        rev = rev * 3 + (temp % 3);
        temp /= 3;
    }
    return rev * p3;
}

seq_t a(idx_t n)
{
    seq_t v = A265365_rev3((seq_t)n);
    return A265365_rev3(v * 8) / 8;
}
