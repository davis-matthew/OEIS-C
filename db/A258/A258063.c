/*
 * A258063  Smallest m such that A258062(m) = n.
 * https://oeis.org/A258063
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = smallest m such that A258062(m) = n, where A258062 lists
 *            the run lengths of A188967; computed by scanning A188967 and
 *            counting runs
 * Range:     u8 n <= 10, u16 n <= 31, u32 n <= 64, u64 n <= 64, u128 n <= 64,
 *            big any n
 * Validated: partial, pass, 64 terms through n = 64 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A258063_f(idx_t n)
{
    int val = 0;
    while (n > 1)
    {
        if (n % 3 == 1)
        {
            n = (n + 2) / 3;
        }
        else
        {
            val ^= 1;
            idx_t fl = (n + 2) / 3;
            n = n - fl;
        }
    }
    return val;
}

seq_t a(idx_t n)
{
    idx_t runs = 0;
    idx_t k = 1;
    int prev = A258063_f(1);
    idx_t len = 1;
    for (;;)
    {
        k++;
        int v = A258063_f(k);
        if (v == prev)
        {
            len++;
        }
        else
        {
            runs++;
            if (len == n)
                return (seq_t)runs;
            len = 1;
            prev = v;
        }
    }
}
