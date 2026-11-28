/*
 * A039004  Numbers whose base-4 representation has the same number of 1's and
 *          2's.
 * https://oeis.org/A039004
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, easy
 * Formula:   not stated
 * Range:     u8 n <= 70, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big n <= 8564
 * Validated: full, timeout, 8564 terms through n = 8564 (2026-11-20)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

/* Implements OEIS A039004: numbers whose base‑4 representation has
 * the same number of 1’s and 2’s.
 * The function enumerates non‑negative integers in increasing order
 * and returns the n‑th such number (1‑based index). */

#include <stdbool.h>

/* Return true if x has equal counts of digits '1' and '2' in base 4. */
static inline bool fair(seq_t x)
{
    seq_t cnt1 = 0, cnt2 = 0;
    while (x)
    {
        seq_t d = x % 4;
        if (d == 1) ++cnt1;
        else if (d == 2) ++cnt2;
        x /= 4;
    }
    return cnt1 == cnt2;
}

/* a(n) – 1‑based index of the nth number with equal numbers of 1’s
 * and 2’s in its base‑4 representation. */
seq_t a(idx_t n)
{
    idx_t found = 0;
    seq_t x = 0;

    while (true)
    {
        if (fair(x))
        {
            ++found;
            if (found == n)
                return x;
        }
        ++x;
    }
}
