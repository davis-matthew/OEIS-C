/*
 * A151844  If A151843 is regarded as a triangle then the rows converge to
 *          this sequence.
 * https://oeis.org/A151844
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A151843(n) + A151843(n+1), where
 *            A151843(0)=A151843(1)=A151843(2)=0 and, for n>=3 with n=2^i+j,
 *            0<=j<2^i, A151843(n) = A151843(j) + A151843(j+1), plus 1 if
 *            j=2^i-1
 * Range:     u8 n <= 99, u16 n <= 99, u32 n <= 99, u64 n <= 99, u128 n <= 99,
 *            big any n
 * Validated: partial, pass, 100 terms through n = 99 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    size_t m = (size_t)n + 1;
    seq_t *t = mem_new(seq_t, m + 2);
    for (size_t i = 3; i <= m; ++i) {
        size_t p = 1;
        while (p * 2 <= i) p *= 2;
        size_t j = i - p;
        seq_t v = t[j] + t[j + 1];
        if (j == p - 1) ++v;
        t[i] = v;
    }
    seq_t res = t[(size_t)n] + t[(size_t)n + 1];
    mem_free(t);
    return res;
}
