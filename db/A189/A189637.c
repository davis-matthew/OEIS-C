/*
 * A189637  Positions of 1 in A116178; complement of A189636.
 * https://oeis.org/A189637
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with m == 0 (mod 3), or m == 2 (mod 3) and
 *            (m+1)/3 itself in the sequence; found by linear search
 * Range:     u8 n <= 126, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A189637_in(idx_t m)
{
    for (;;) {
        idx_t r = m % 3;
        if (r == 0) return true;
        if (r == 1) return false;
        m = (m + 1) / 3;
    }
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t m = 0;
    while (count < n) {
        m++;
        if (A189637_in(m)) count++;
    }
    return (seq_t)m;
}
