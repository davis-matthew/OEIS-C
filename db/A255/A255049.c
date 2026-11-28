/*
 * A255049  a(n) = 2*A160552(n).
 * https://oeis.org/A255049
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   a(n) = 2*A160552(n), where A160552(0)=0, A160552(1)=1, and
 *            A160552(2^i+j) = 2*A160552(j) + A160552(j+1) for 0 <= j < 2^i
 * Range:     u8 n <= 61, u16 n <= 68, u32 n <= 68, u64 n <= 68, u128 n <= 68,
 *            big any n
 * Validated: partial, pass, 69 terms through n = 68 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    size_t N = (size_t)n;
    seq_t *c = mem_new(seq_t, N + 2);
    c[0] = (seq_t)0;
    c[1] = (seq_t)1;
    size_t power = 1;
    for (size_t k = 2; k <= N; ++k) {
        if (power * 2 <= k) power *= 2;
        size_t j = k - power;
        c[k] = c[j] * 2 + c[j + 1];
    }
    seq_t r = c[N] * 2;
    mem_free(c);
    return r;
}
