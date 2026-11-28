/*
 * A392200  a(n) = gcd(A381466(n-1), n).
 * https://oeis.org/A392200
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = gcd(A381466(n-1), n); A381466(0) = 4, and for m > 0,
 *            A381466(m) = A381466(m-1) + m if g = 1, otherwise m/g, where g =
 *            gcd(A381466(m-1), m)
 * Range:     u8 n <= 83, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   gcd
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/gcd.h"

seq_t a(idx_t n)
{
    seq_t prev = (seq_t)4;
    for (idx_t i = 1; i < n; ++i) {
        seq_t ci = (seq_t)i;
        seq_t g = gcd(prev, ci);
        if (g == (seq_t)1)
            prev = prev + ci;
        else
            prev = ci / g;
    }
    return gcd(prev, (seq_t)n);
}
