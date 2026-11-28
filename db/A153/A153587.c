/*
 * A153587  a(n) = n mod (A062383(n) - n).
 * https://oeis.org/A153587
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = n mod (A062383(n) - n), where A062383(n) is the least
 *            power of 2 greater than n
 * Range:     u8 n <= 127, u16 n <= 1024, u32 n <= 1024, u64 n <= 1024,
 *            u128 n <= 1024, big any n
 * Validated: full, pass, 1025 terms through n = 1024 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A062383_a(idx_t n)
{
    seq_t m = (seq_t)n + 1;
    seq_t p = 1;
    while (p < m)
        p <<= 1;
    return p;
}

seq_t a(idx_t n)
{
    seq_t nn = (seq_t)n;
    seq_t d = A062383_a(n) - nn;   /* always >= 1 */
    return nn % d;
}
