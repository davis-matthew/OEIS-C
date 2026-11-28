/*
 * A038149  a(n) = max T(n,k), with T as in A037027.
 * https://oeis.org/A038149
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = max_{0<=k<=n} T(n,k), T as in A037027: T(n,0) =
 *            Fibonacci(n+1), T(n,k) = T(n-1,k) + T(n-2,k) + T(n-1,k-1),
 *            T(n,k) = 0 for k>n; row 0 is T(0,0) = 1
 * Range:     u8 n <= 7, u16 n <= 14, u32 n <= 27, u64 n <= 30, u128 n <= 30,
 *            big any n
 * Validated: partial, pass, 31 terms through n = 30 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t sz = (size_t)n + 2;
    seq_t *r0 = mem_new(seq_t, sz);
    seq_t *r1 = mem_new(seq_t, sz);
    seq_t *r2 = mem_new(seq_t, sz);
    if (!r0 || !r1 || !r2) {
        mem_free(r0); mem_free(r1); mem_free(r2);
        return 0;
    }
    seq_t *p2 = r0, *p1 = r1, *cur = r2;
    p1[0] = 1;
    seq_t best = 1;
    for (size_t i = 1; i <= (size_t)n; ++i) {
        cur[0] = p1[0] + p2[0];
        best = cur[0];
        for (size_t j = 1; j <= i; ++j) {
            cur[j] = p1[j] + p2[j] + p1[j - 1];
            if (cur[j] > best) best = cur[j];
        }
        seq_t *t = p2;
        p2 = p1;
        p1 = cur;
        cur = t;
    }
    mem_free(r0); mem_free(r1); mem_free(r2);
    return best;
}
