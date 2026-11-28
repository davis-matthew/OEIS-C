/*
 * A112912  Column 1 of triangle A112911.
 * https://oeis.org/A112912
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n-1} (n-k+1)*A088716(k)*a(n-k-1), a(0) = 1;
 *            A088716(0)=1, A088716(m) = Sum_{k=1..m}
 *            k*A088716(k-1)*A088716(m-k)
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 10, u64 n <= 18, u128 n <= 18,
 *            big any n
 * Validated: partial, pass, 19 terms through n = 18 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    seq_t *b = mem_new(seq_t, N + 1);
    seq_t *c = mem_new(seq_t, N + 1);
    b[0] = 1;
    for (size_t i = 1; i <= N; ++i) {
        seq_t s = 0;
        for (size_t k = 1; k <= i; ++k) {
            seq_t t = b[k - 1] * b[i - k];
            t = t * (seq_t)k;
            s += t;
        }
        b[i] = s;
    }
    c[0] = 1;
    for (size_t i = 1; i <= N; ++i) {
        seq_t s = 0;
        for (size_t k = 0; k < i; ++k) {
            seq_t t = b[k] * c[i - k - 1];
            t = t * (seq_t)(i - k + 1);
            s += t;
        }
        c[i] = s;
    }
    seq_t r = c[N];
    mem_free(b);
    mem_free(c);
    return r;
}
