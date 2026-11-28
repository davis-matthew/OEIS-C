/*
 * A153345  Triangle read by rows, A000012 * A055830.
 * https://oeis.org/A153345
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(r,k) = Sum_{i=k..r} B(i,k), where B is triangle A055830
 *            (partial sums of its columns); B(0,0)=1, B(i,0)=Fibonacci(i+1),
 *            B(i,i)=0 for i>=1, B(i,j)=B(i-1,j-1)+B(i-1,j)+B(i-2,j); a(n) is
 *            read by rows, row r = 1,2,3,
 * Range:     u8 n <= 38, u16 n <= 78, u32 n <= 78, u64 n <= 78, u128 n <= 78,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 78 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t m = n - 1;
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= m) r++;
    idx_t k = m - r * (r + 1) / 2;
    /* Row r of the output uses A055830 rows 0..r */
    idx_t R = r;
    size_t sz = (size_t)R + 2;
    seq_t *p2 = mem_new(seq_t, sz);
    seq_t *p1 = mem_new(seq_t, sz);
    seq_t *cur = mem_new(seq_t, sz);
    seq_t *S = mem_new(seq_t, sz);
    seq_t fprev = 0, fcur = 1; /* F(i), F(i+1) with i = 0 */
    for (idx_t i = 0; i <= R; i++) {
        for (size_t j = 0; j < sz; j++) cur[j] = 0;
        cur[0] = fcur;
        for (idx_t j = 1; j < i; j++) {
            cur[j] = p1[j - 1] + p1[j] + p2[j];
        }
        if (i >= 1) cur[i] = 0;
        for (idx_t j = 0; j <= i; j++) S[j] += cur[j];
        /* shift rows */
        seq_t *t = p2;
        p2 = p1;
        p1 = cur;
        cur = t;
        seq_t nf = fprev + fcur;
        fprev = fcur;
        fcur = nf;
    }
    seq_t res = S[k];
    mem_free(p2);
    mem_free(p1);
    mem_free(cur);
    mem_free(S);
    return res;
}
