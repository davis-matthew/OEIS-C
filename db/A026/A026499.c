/*
 * A026499  a(n) = length of n-th run of identical symbols in A026498.
 * https://oeis.org/A026499
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = length of n-th run of equal terms in A026498, where
 *            A026498(k) = 1 + (parity of binary weight of 3k+1); computed by
 *            scanning runs
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static unsigned A026499_tm(uint64_t k)
{
    uint64_t x = 3ULL * k + 1ULL;
    unsigned p = 0;
    while (x)
    {
        p ^= (unsigned)(x & 1ULL);
        x >>= 1;
    }
    return p;
}

seq_t a(idx_t n)
{
    uint64_t k = 0;
    uint64_t i;
    unsigned v = A026499_tm(0);
    uint64_t len = 0;
    for (i = 1; i <= (uint64_t)n; i++)
    {
        len = 0;
        v = A026499_tm(k);
        while (A026499_tm(k) == v)
        {
            len++;
            k++;
        }
    }
    return (seq_t)len;
}
