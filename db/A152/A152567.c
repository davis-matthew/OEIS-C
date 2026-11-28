/*
 * A152567  Numbers k such that A049445(k) is odd.
 * https://oeis.org/A152567
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = the n-th index m such that A049445(m) is odd; computed by
 *            a sequential search over k, counting the k whose popcount
 *            divides k
 * Range:     u8 n <= 9, u16 n <= 1855, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big n <= 3627
 * Validated: full, timeout, 3627 terms through n = 3627 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static inline seq_t A152567_pop(seq_t x)
{
    seq_t c = 0;
    while (x != 0)
    {
        c += (x & 1);
        x >>= 1;
    }
    return c;
}

seq_t a(idx_t n)
{
    idx_t found = 0;
    seq_t m = 0;
    seq_t k = 1;
    while (1)
    {
        seq_t pc = A152567_pop(k);
        if (k % pc == 0)
        {
            ++m;
            if ((k & 1) != 0)
            {
                ++found;
                if (found == n)
                    return m;
            }
        }
        ++k;
    }
}
