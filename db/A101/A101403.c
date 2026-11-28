/*
 * A101403  Number of times that n occurs in A101402.
 * https://oeis.org/A101403
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = number of m >= 0 with A101402(m) = n, where A101402(0)=0,
 *            A101402(1)=1, and for m in (h, 2h], h a power of 2: A101402(m) =
 *            A101402(h) + A101402(m-1-h). Computed by building A101402 block
 *            by block until block values exceed n, then counting
 * Range:     u8 n <= 181, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    seq_t target = (seq_t)n;
    idx_t h = 1;
    idx_t cap = 2;
    seq_t *v = mem_new(seq_t, cap);
    if (!v) abort();
    v[0] = (seq_t)0;
    v[1] = (seq_t)1;
    while (v[(long long)h] <= target)
    {
        idx_t ncap = 2 * h + 1;
        if (ncap > cap)
        {
            seq_t *t = mem_resize(seq_t, v, ncap);
            if (!t) abort();
            v = t;
            cap = ncap;
        }
        for (idx_t i = h + 1; i <= 2 * h; ++i)
            v[(long long)i] = v[(long long)h] + v[(long long)(i - 1 - h)];
        h *= 2;
    }
    seq_t count = (seq_t)0;
    for (idx_t i = 0; i <= h; ++i)
        if (v[(long long)i] == target) ++count;
    mem_free(v);
    return count;
}
