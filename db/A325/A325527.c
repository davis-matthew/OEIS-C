/*
 * A325527  Difference sequence of A325463.
 * https://oeis.org/A325527
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = A325463(n+1) - A325463(n); A325463 found by a sieve of
 *            the rule: m is in iff (m even and m/2 not in) or (m ≡ 2 mod 3
 *            and (m+1)/3 not in)
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>

seq_t a(idx_t n)
{
    if (n == 0)
        return 0;
    size_t limit = 256;
    for (;;)
    {
        unsigned char *in = (unsigned char *)calloc(limit + 1, 1);
        if (!in)
            return 0;
        idx_t count = 0;
        size_t first = 0;
        for (size_t m = 2; m <= limit; ++m)
        {
            unsigned char v = 0;
            if ((m & 1) == 0 && !in[m / 2])
                v = 1;
            if (!v && m % 3 == 2 && !in[(m + 1) / 3])
                v = 1;
            in[m] = v;
            if (v)
            {
                ++count;
                if (count == n)
                    first = m;
                else if (count == n + 1)
                {
                    free(in);
                    return (seq_t)(m - first);
                }
            }
        }
        free(in);
        limit *= 2;
    }
}
