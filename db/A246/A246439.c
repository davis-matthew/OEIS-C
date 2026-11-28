/*
 * A246439  Numbers m such that A164349(m) = 1.
 * https://oeis.org/A246439
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 0 with A164349(m) = 1 (A164349 per its
 *            definition); computed by scanning m upward
 * Range:     u8 n <= 91, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static unsigned A164349_a(idx_t n)
{
    if (n == 0)
        return 0;
    if (n == 1)
        return 1;
    idx_t i = n;
    idx_t base = 1;
    idx_t k = 0;
    while (base <= i - 1) {
        base <<= 1;
        ++k;
    }
    while (k > 0) {
        idx_t lenPrev = (base >> 1) + 1;
        if (i >= lenPrev)
            i -= lenPrev;
        base >>= 1;
        --k;
    }
    return (unsigned)i;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t m = 0;
    while (1) {
        if (A164349_a(m) == 1) {
            ++count;
            if (count == n)
                return (seq_t)m;
        }
        ++m;
    }
}
