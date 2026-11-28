/*
 * A297780  Number of distinct runs in base-12 digits of n.
 * https://oeis.org/A297780
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, easy
 * Formula:   a(n) = number of distinct digits of n in base 12
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>

/* a run is a maximal block of equal digits, identified by its digit and
   length; count the distinct (digit, length) pairs (the old code counted
   distinct digits) */
seq_t a(idx_t n)
{
    unsigned char seen[12][64] = {{0}};
    seq_t cnt = 0;
    idx_t x = n;
    if (n == 0) return (seq_t)0;
    while (x != 0) {
        unsigned d = (unsigned)(x % 12u), len = 0;
        while (x != 0 && (unsigned)(x % 12u) == d) { x /= 12u; len++; }
        if (!seen[d][len]) { seen[d][len] = 1; cnt++; }
    }
    return cnt;
}
