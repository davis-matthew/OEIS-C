/*
 * A400405  Deterministic version of the random Fibonacci sequence, with signs
 *          from A076478 and the seed as (0,1).
 * https://oeis.org/A400405
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = a(n-1) + a(n-2) if A076478(n-2) = 1, otherwise a(n) =
 *            a(n-1) - a(n-2), a(0) = 0, a(1) = 1. A076478 is read bit by bit:
 *            write m = 2, 3, 4, ... in binary and drop the leading 1
 * Range:     i8 n <= 60, i16 n <= 91, i32 n <= 179, i64 n <= 395,
 *            i128 n <= 808, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (n == 1) return (seq_t)1;
    seq_t x = 0, y = 1; /* a(k-2), a(k-1) */
    idx_t k = 2;
    for (idx_t m = 2; ; ++m) {
        int len = 0;
        idx_t t = m;
        while (t > 1) { t >>= 1; ++len; }   /* bits after the leading 1 */
        for (int s = len - 1; s >= 0; --s) {
            unsigned bit = (unsigned)((m >> s) & 1U);
            seq_t z = bit ? (seq_t)(y + x) : (seq_t)(y - x);
            x = y;
            y = z;
            if (k == n) return y;
            ++k;
        }
    }
}
