/*
 * A130018  Eigensequence of A053121.
 * https://oeis.org/A130018
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n-1} A053121(n-1,k)*a(k) for n>0, a(0)=1; where
 *            A053121(r,m) = A053121(r-1,m-1) + A053121(r-1,m+1),
 *            A053121(0,0)=1 (Catalan triangle)
 * Range:     u8 n <= 8, u16 n <= 13, u32 n <= 21, u64 n <= 29, u128 n <= 29,
 *            big any n
 * Validated: partial, pass, 30 terms through n = 29 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    seq_t *av = mem_new(seq_t, N + 2);
    seq_t *prev = mem_new(seq_t, N + 3);
    seq_t *cur = mem_new(seq_t, N + 3);
    av[0] = 1;
    prev[0] = 1; /* triangle row 0 */
    for (size_t i = 1; i <= N; i++) {
        /* prev holds triangle row i-1 */
        seq_t s = 0;
        for (size_t k = 0; k < i; k++)
            s += prev[k] * av[k];
        av[i] = s;
        /* advance to row i */
        for (size_t m = 0; m <= i; m++) {
            seq_t l = (m > 0) ? prev[m - 1] : (seq_t)0;
            cur[m] = l + prev[m + 1];
        }
        cur[i + 1] = 0;
        seq_t *t = prev; prev = cur; cur = t;
    }
    seq_t res = av[N];
    mem_free(av);
    mem_free(prev);
    mem_free(cur);
    return res;
}
