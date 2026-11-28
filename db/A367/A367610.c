/*
 * A367610  Comma transform of A367362.
 * https://oeis.org/A367610
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, look
 * Formula:   a(n) = 10 fd(n) + (n mod 10 if nonzero, else fd(n+1)), fd = first
 *            decimal digit: A367362(i) = 10 (i mod 10) + fd(i+1) ends in
 *            fd(i+1) and starts with i mod 10 (fd(i+1) when that is 0)
 * Range:     u8 n <= 9999, u16 n <= 9999, u32 n <= 9999, u64 n <= 9999,
 *            u128 n <= 9999, big any n
 * Validated: full, pass, 9999 terms through n = 9999 (2026-11-24)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* The old code used a zero-replacement rule that gave a(120) = 12 (it is 11). */
static uint64_t A367610_fd(uint64_t x)
{
    while (x >= 10) x /= 10;
    return x;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n, r = N % 10;
    if (r == 0) r = A367610_fd(N + 1);
    return (seq_t)(10 * A367610_fd(N) + r);
}
