/*
 * A170903  a(n) = 2*A160552(n)-1.
 * https://oeis.org/A170903
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 2*A160552(n)-1, where A160552(0)=0, A160552(1)=1,
 *            A160552(2^i+j) = 2*A160552(j) + A160552(j+1) for 0 <= j < 2^i
 * Range:     u8 n <= 61, u16 n <= 77, u32 n <= 77, u64 n <= 77, u128 n <= 77,
 *            big any n
 * Validated: partial, pass, 77 terms through n = 77 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    seq_t *c = mem_new(seq_t, N + 2);
    c[0] = 0;
    c[1] = 1;
    size_t p = 1;
    for (size_t k = 2; k <= N; ++k) {
        if (p * 2 <= k) p *= 2;
        size_t j = k - p;
        c[k] = c[j] * 2 + c[j + 1];
    }
    seq_t r = c[N] * 2 - 1;
    mem_free(c);
    return r;
}
