/*
 * A055839  T(2n+5,n), where T is the array in A055830.
 * https://oeis.org/A055839
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   T(2n+5,n) of A055830, where T(0,0)=1, T(1,0)=1, T(1,1)=0,
 *            T(i,0)=Fib(i+1) for i>=2, T(i,j)=T(i-1,j-1)+T(i-1,j)+T(i-2,j)
 *            for i>=2, j>=1, and T(i,j)=0 for j>i
 * Range:     u8 n <= 1, u16 n <= 5, u32 n <= 11, u64 n <= 25, u128 n <= 51,
 *            big any n
 * Validated: full, pass, 501 terms through n = 500 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    size_t R = 2 * N + 5;
    size_t w = N + 1;
    seq_t *p2 = mem_new(seq_t, w);
    seq_t *p1 = mem_new(seq_t, w);
    seq_t *cur = mem_new(seq_t, w);
    if (!p2 || !p1 || !cur) exit(1);
    p2[0] = (seq_t)1;   /* row 0 */
    p1[0] = (seq_t)1;   /* row 1 */
    seq_t fa = (seq_t)1, fb = (seq_t)2;   /* Fib(2), Fib(3) at i = 2 */
    for (size_t i = 2; i <= R; ++i) {
        cur[0] = fb;
        for (size_t k = 1; k <= N; ++k) {
            if (k < i) cur[k] = p1[k] + p1[k - 1] + p2[k];
            else cur[k] = (seq_t)0;
        }
        seq_t nf = fa + fb;
        fa = fb;
        fb = nf;
        seq_t *t = p2;
        p2 = p1;
        p1 = cur;
        cur = t;
    }
    seq_t res = p1[N];
    mem_free(p2);
    mem_free(p1);
    mem_free(cur);
    return res;
}
