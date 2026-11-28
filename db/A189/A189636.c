/*
 * A189636  Positions of 0 in A116178; complement of A189637.
 * https://oeis.org/A189636
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with A116178(m) = 0, where A116178 is z(3k) =
 *            1, z(3k+1) = 0, z(3k-1) = z(k). Computed by linear search
 * Range:     u8 n <= 86, u16 n <= 86, u32 n <= 86, u64 n <= 86, u128 n <= 86,
 *            big any n
 * Validated: partial, pass, 86 terms through n = 86 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* Returns 1 if m is a position of 0 in A116178 (the rule is inferred from the
   listed terms, not from the A116178 code in the prompt). */
static int A189636_is_zero(idx_t m)
{
    for (;;)
    {
        switch (m % 3)
        {
            case 0:
                return 0;
            case 1:
                return 1;
            default:
                m = (m + 1) / 3;
                break;
        }
    }
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t m = 0;
    while (count < n)
    {
        m++;
        if (A189636_is_zero(m))
            count++;
    }
    return (seq_t)m;
}
