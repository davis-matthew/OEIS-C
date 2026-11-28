/*
 * A026180  a(n) = s(k), where k is the n-th number such that s(j)<s(k) for
 *          all j<k, where s = A026177.
 * https://oeis.org/A026180
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A026177(A026179(n)); A026179 = numbers 1 and (3i+2)*3^j
 *            in increasing order; A026177 computed by direct simulation of
 *            its definition
 * Range:     u8 n <= 52, u16 n <= 52, u32 n <= 52, u64 n <= 52, u128 n <= 52,
 *            big any n
 * Validated: partial, pass, 52 terms through n = 52 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;

    /* find k = A026179(n) */
    idx_t k = 1;
    idx_t count = 1;
    while (count < n) {
        ++k;
        idx_t r = k;
        while (r % 3 == 0) r /= 3;
        if (r % 3 == 2) ++count;
    }

    /* simulate A026177 up to index k (processing i up to 2k) */
    idx_t size = 3 * k + 2;
    seq_t *s = mem_new(seq_t, (size_t)size);
    if (!s) abort();
    s[1] = (seq_t)1;
    for (idx_t i = 2; i <= 2 * k; ++i) {
        idx_t h = i >> 1;
        idx_t L = i - h;
        idx_t R = i + h;
        if ((i & 1U) || s[L] != 0) {
            if (s[R] == 0) s[R] = (seq_t)i;
        } else {
            if (s[L] == 0) s[L] = (seq_t)i;
        }
    }
    seq_t res = s[k];
    mem_free(s);
    return res;
}
