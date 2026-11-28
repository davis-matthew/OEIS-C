/*
 * A038137  Reflection of A037027: T(n,m) = U(n,n-m), m=0..n, where U is as in
 *          A037027.
 * https://oeis.org/A038137
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn, tabl
 * Formula:   T(n,k) = T(n-1,k) + T(n-1,k-1) + T(n-2,k-2), T(0,0) = 1, T(n,k)
 *            = 0 if k < 0 or k > n; a(n) is the triangle read by rows
 * Range:     u8 n <= 40, u16 n <= 128, u32 n <= 421, u64 n <= 1515,
 *            u128 n <= 5523, big any n
 * Validated: full, pass, 11476 terms through n = 11475 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 0;
    while (((r + 1) * (r + 2)) / 2 <= n) r++;
    idx_t k = n - (r * (r + 1)) / 2;

    size_t sz = (size_t)r + 1;
    seq_t *p2 = mem_new(seq_t, sz);
    seq_t *p1 = mem_new(seq_t, sz);
    seq_t *cur = mem_new(seq_t, sz);

    p1[0] = 1; /* row 0 */
    for (size_t i = 1; i <= (size_t)r; i++) {
        for (size_t j = 0; j <= i; j++) {
            seq_t v = 0;
            if (j <= i - 1) v += p1[j];
            if (j >= 1 && j - 1 <= i - 1) v += p1[j - 1];
            if (i >= 2 && j >= 2 && j - 2 <= i - 2) v += p2[j - 2];
            cur[j] = v;
        }
        seq_t *t = p2;
        p2 = p1;
        p1 = cur;
        cur = t;
    }
    seq_t res = p1[(size_t)k];
    mem_free(p2);
    mem_free(p1);
    mem_free(cur);
    return res;
}
