/*
 * A194429  Numbers n such that there is no i >= 0 for which A053392(i) = n.
 * https://oeis.org/A194429
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th m >= 1 with no i >= 0 such that A053392(i) = m.
 *            Computed by search: m is in the image iff its digits split into
 *            tokens (a digit, or 10..18) that are consecutive-pair sums of
 *            some digit string whose first digit is nonzero; checked with a
 *            DP over positions
 * Range:     u8 n <= 55, u16 n <= 68, u32 n <= 68, u64 n <= 68, u128 n <= 68,
 *            big any n
 * Validated: partial, pass, 68 terms through n = 68 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A194429_in_image(uint64_t m)
{
    int dig[24];
    int len = 0;
    uint64_t t = m;
    while (t > 0) {
        dig[len++] = (int)(t % 10);
        t /= 10;
    }
    /* reverse to most-significant-first */
    for (int i = 0, j = len - 1; i < j; ++i, --j) {
        int x = dig[i]; dig[i] = dig[j]; dig[j] = x;
    }
    unsigned mask[26];
    for (int i = 0; i <= len + 1; ++i) mask[i] = 0;
    mask[0] = 0x3FEu; /* first digit 1..9 */
    for (int p = 0; p < len; ++p) {
        if (!mask[p]) continue;
        int s = dig[p];
        for (int d = 0; d <= 9; ++d) {
            if (!(mask[p] & (1u << d))) continue;
            int nd = s - d;
            if (nd >= 0 && nd <= 9) mask[p + 1] |= 1u << nd;
        }
        if (dig[p] == 1 && p + 1 < len) {
            int s2 = 10 + dig[p + 1];
            if (s2 <= 18) {
                for (int d = 0; d <= 9; ++d) {
                    if (!(mask[p] & (1u << d))) continue;
                    int nd = s2 - d;
                    if (nd >= 0 && nd <= 9) mask[p + 2] |= 1u << nd;
                }
            }
        }
    }
    return mask[len] != 0;
}

seq_t a(idx_t n)
{
    uint64_t count = 0;
    uint64_t m = 0;
    while (count < (uint64_t)n) {
        ++m;
        if (!A194429_in_image(m)) ++count;
    }
    return (seq_t)m;
}
