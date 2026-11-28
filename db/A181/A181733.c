/*
 * A181733  a(n) = A139708(n) - A092323(n).
 * https://oeis.org/A181733
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A139708(n) - A092323(n), where A139708(n) is n's binary
 *            rotated left until a leading 1 returns (at least one rotation),
 *            and A092323(n) = 2^floor(log2(n)) - 1
 * Range:     u8 n <= 63, u16 n <= 63, u32 n <= 63, u64 n <= 63, u128 n <= 63,
 *            big any n
 * Validated: partial, pass, 63 terms through n = 63 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

seq_t a(idx_t n)
{
    if (n == 0) return 0;

    /* L = bit length of n */
    unsigned L = 0;
    idx_t tmp = n;
    while (tmp > 0) {
        tmp >>= 1;
        ++L;
    }

    seq_t top = (seq_t)1 << (L - 1);
    seq_t low = top - 1;
    seq_t val = (seq_t)n;

    /* rotate left within L bits at least once, until the leading bit is 1 */
    do {
        val = ((val & low) << 1) | (val >> (L - 1));
    } while ((val & top) == 0);

    /* A092323(n) = 2^(L-1) - 1 = top - 1 */
    return val - low;
}
