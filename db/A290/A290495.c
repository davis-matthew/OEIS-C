/*
 * A290495  The number of self-inverse Boolean functions of n variables.
 * https://oeis.org/A290495
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000085(2^n), where A000085(m) = A000085(m-1) +
 *            (m-1)*A000085(m-2), A000085(0) = A000085(1) = 1
 * Range:     u8 n <= 2, u16 n <= 3, u32 n <= 4, u64 n <= 4, u128 n <= 5,
 *            big any n
 * Validated: partial, pass, 8 terms through n = 7 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A000085_a(idx_t n)
{
    seq_t prev = 1; /* a(0) */
    seq_t cur = 1;  /* a(1) */
    idx_t i;
    if (n < 2)
        return cur;
    for (i = 2; i <= n; i++) {
        seq_t next = cur + (seq_t)(i - 1) * prev;
        prev = cur;
        cur = next;
    }
    return cur;
}

seq_t a(idx_t n)
{
    if (n >= 63)
        return 0; /* far beyond any feasible computation */
    return A000085_a((idx_t)1 << n);
}
