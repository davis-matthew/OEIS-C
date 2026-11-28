/*
 * A205859  s(k)-s(j), where the pairs (k,j) are given by A205857 and A205858,
 *          and s(k) denotes the (k+1)-st Fibonacci number.
 * https://oeis.org/A205859
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = s(k)-s(j) for the n-th pair (k,j), j<k, ordered by k then
 *            j, with 6 | s(k)-s(j), s(m)=Fibonacci(m+1); found by direct
 *            search using period-24 Fibonacci residues mod 6
 * Range:     u8 n <= 8, u16 n <= 38, u32 n <= 41, u64 n <= 41, u128 n <= 41,
 *            big any n
 * Validated: partial, pass, 41 terms through n = 41 (2026-11-21)
 * Helpers:   fibonacci
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/fibonacci.h"

static unsigned A205859_res(idx_t m)
{
    unsigned f[24];
    f[0] = 0; f[1] = 1;
    for (int i = 2; i < 24; ++i) f[i] = (f[i-1] + f[i-2]) % 6;
    return f[(m + 1) % 24];
}

seq_t a(idx_t n)
{
    idx_t produced = 0;
    for (idx_t k = 2; ; ++k)
    {
        unsigned rk = A205859_res(k);
        for (idx_t j = 1; j < k; ++j)
        {
            if (A205859_res(j) == rk)
            {
                ++produced;
                if (produced == n)
                    return fibonacci(k + 1) - fibonacci(j + 1);
            }
        }
    }
}
