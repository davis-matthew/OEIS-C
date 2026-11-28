/*
 * A061311  Length of n-th term of A061074, or 0 if no term of A061074 of
 *          length n.
 * https://oeis.org/A061311
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = number of digits of A061074(n), i.e. the least L such
 *            that the first L digits of 1234567890123... form a number
 *            divisible by n; 0 if none. Computed by a search over (remainder,
 *            digit position) states, which is bounded by 10n steps
 * Range:     u8 n <= 76, u16 n <= 76, u32 n <= 76, u64 n <= 76, u128 n <= 76,
 *            big any n
 * Validated: partial, pass, 76 terms through n = 76 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    uint64_t rem = 0;
    uint64_t limit = (uint64_t)n * 10;
    unsigned d = 0;
    for (uint64_t L = 1; L <= limit; L++) {
        d = (unsigned)(L % 10);   /* digits 1,2,...,9,0,1,... */
        rem = (rem * 10 + d) % (uint64_t)n;
        if (rem == 0) return (seq_t)L;
    }
    return (seq_t)0;
}
