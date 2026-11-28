/*
 * A155728  INVERTi transform of A054765: (1, 3, 19, 160, 1744, ...).
 * https://oeis.org/A155728
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  eigen, nonn
 * Formula:   a(n) = c(n) - Sum_{k=1..n-1} a(k)*c(n-k), where c(n) =
 *            A054765(n): c(n+2) = (2n+3)*c(n+1) + (n+1)^2*c(n), c(0) = 0,
 *            c(1) = 1
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 10, u64 n <= 16, u128 n <= 19,
 *            big any n
 * Validated: partial, pass, 19 terms through n = 19 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    if (N == 0) return (seq_t)0;

    seq_t *c = mem_new(seq_t, N + 2);
    seq_t *b = mem_new(seq_t, N + 2);

    c[0] = (seq_t)0;
    c[1] = (seq_t)1;
    for (size_t i = 2; i <= N; ++i) {
        seq_t m1 = (seq_t)2 * (seq_t)i - (seq_t)1;
        seq_t m2 = ((seq_t)i - (seq_t)1) * ((seq_t)i - (seq_t)1);
        c[i] = m1 * c[i - 1] + m2 * c[i - 2];
    }

    for (size_t i = 1; i <= N; ++i) {
        seq_t s = (seq_t)0;
        for (size_t k = 1; k < i; ++k)
            s += b[k] * c[i - k];
        b[i] = c[i] - s;
    }

    seq_t r = b[N];
    mem_free(c);
    mem_free(b);
    return r;
}
