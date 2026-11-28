/*
 * A022908  The sequence M(n) in A022905.
 * https://oeis.org/A022908
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 0; a(n) = A022905(n-1) + 1 for n > 1, where A022905(1) =
 *            1, A022905(m) = A022905(m-1) + 1 + A022905(floor(m/2)) +
 *            A022905(ceil(m/2))
 * Range:     u8 n <= 11, u16 n <= 43, u32 n <= 294, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)0;

    idx_t m = n - 1;
    seq_t *c = mem_new(seq_t, (size_t)m + 1);
    if (!c) return (seq_t)0;

    c[1] = (seq_t)1;
    for (idx_t i = 2; i <= m; ++i) {
        idx_t half = i / 2;
        idx_t ceil_half = i - half;
        c[i] = c[i - 1] + (seq_t)1 + c[half] + c[ceil_half];
    }

    seq_t result = c[m] + (seq_t)1;
    mem_free(c);
    return result;
}
