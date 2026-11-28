/*
 * A054101  T(n,n-1), array T as in A054098.
 * https://oeis.org/A054101
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n,n-1) in A054098: T(n,0)=1, T(1,1)=2, T(n,1)=r(n-1),
 *            T(n,k)=T(n,k-1)+(-1)^(k+1)*r(n-k) for k>=2, where r(h)=sum of
 *            row h of T (rows indexed from 0)
 * Range:     u8 n <= 6, u16 n <= 9, u32 n <= 14, u64 n <= 19, u128 n <= 19,
 *            big any n
 * Validated: partial, pass, 19 terms through n = 19 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t *A054101_rs = NULL;   /* row sums */
static seq_t *A054101_v = NULL;    /* T(m,m-1) */
static size_t A054101_done = 0;    /* rows computed */
static size_t A054101_cap = 0;

static void A054101_build(size_t n)
{
    if (n + 1 > A054101_cap) {
        size_t nc = n + 1 > 2 * A054101_cap ? n + 1 : 2 * A054101_cap;
        if (nc < 16) nc = 16;
        A054101_rs = mem_resize(seq_t, A054101_rs, nc);
        A054101_v = mem_resize(seq_t, A054101_v, nc);
        A054101_cap = nc;
    }
    while (A054101_done <= n) {
        size_t m = A054101_done;
        seq_t t = 1, sum = 1;
        if (m == 0) {
            A054101_v[0] = 0;
        } else {
            if (m == 1) A054101_v[1] = 1;
            for (size_t k = 1; k <= m; k++) {
                if (k == 1) {
                    t = (m == 1) ? (seq_t)2 : A054101_rs[m - 1];
                } else if (k & 1) {
                    t = t + A054101_rs[m - k];
                } else {
                    t = t - A054101_rs[m - k];
                }
                sum += t;
                if (k == m - 1) A054101_v[m] = t;
            }
        }
        A054101_rs[m] = sum;
        A054101_done++;
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    A054101_build((size_t)n);
    return A054101_v[(size_t)n];
}
