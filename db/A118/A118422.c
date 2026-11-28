/*
 * A118422  High-water marks of A118421.
 * https://oeis.org/A118422
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th strict record (high-water mark) of A118421, where
 *            A118421(m) = number of integer solutions to m = x^2 + (2y)^2 +
 *            z(z+1)/2; computed by a sieve with a doubling limit
 * Range:     u8 n <= 22, u16 n <= 47, u32 n <= 47, u64 n <= 47, u128 n <= 47,
 *            big any n
 * Validated: partial, pass, 47 terms through n = 47 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    long long L = 64;
    for (;;)
    {
        seq_t *r = mem_new(seq_t, (size_t)L + 1);
        for (long long x = 0; x * x <= L; x++)
        {
            for (long long y = 0; x * x + 4 * y * y <= L; y++)
            {
                long long m = x * x + 4 * y * y;
                int mult = (x ? 2 : 1) * (y ? 2 : 1);
                r[m] += (seq_t)mult;
            }
        }
        seq_t best = 0;
        idx_t recs = 0;
        for (long long m = 1; m <= L; m++)
        {
            seq_t c = 0;
            for (long long i = 0; i * (i + 1) / 2 <= m; i++)
                c += r[m - i * (i + 1) / 2];
            c = c * 2;
            if (c > best)
            {
                best = c;
                recs++;
                if (recs == n)
                {
                    mem_free(r);
                    return best;
                }
            }
        }
        mem_free(r);
        L *= 2;
    }
}
