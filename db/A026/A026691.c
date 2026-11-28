/*
 * A026691  Sum{T(n-k,k)}, 0<=k<=[ n/2 ], T given by A026681.
 * https://oeis.org/A026691
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..floor(n/2)} T(n-k,k), where T is A026681
 *            (T(n,0)=T(n,n)=1; for 1<=k<=n-1, T(n,k)=T(n-1,k-1)+T(n-1,k) if k
 *            or n-k is 2h with 1<=h<=floor(n/4), else
 *            T(n-1,k-1)+T(n-2,k-1)+T(n-1,k))
 * Range:     u8 n <= 10, u16 n <= 20, u32 n <= 33, u64 n <= 33, u128 n <= 33,
 *            big any n
 * Validated: partial, pass, 34 terms through n = 33 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    size_t w = N + 2;
    seq_t *buf0 = mem_new(seq_t, w);
    seq_t *buf1 = mem_new(seq_t, w);
    seq_t *buf2 = mem_new(seq_t, w);
    seq_t *cur = buf0, *p1 = buf1, *p2 = buf2;
    seq_t sum = 0;

    for (size_t r = 0; r <= N; ++r) {
        size_t c = (r < N - r) ? r : (N - r);
        size_t M = 2 * (r / 4);
        for (size_t k = 0; k <= c; ++k) {
            if (k == 0 || k == r) {
                cur[k] = 1;
            } else {
                bool cond = false;
                size_t nk = r - k;
                if ((k % 2 == 0) && k <= M) cond = true;
                else if ((nk % 2 == 0) && nk <= M) cond = true;
                if (cond)
                    cur[k] = p1[k - 1] + p1[k];
                else
                    cur[k] = p1[k - 1] + p2[k - 1] + p1[k];
            }
        }
        if (N - r <= r)
            sum += cur[N - r];
        seq_t *t = p2;
        p2 = p1;
        p1 = cur;
        cur = t;
    }

    mem_free(buf0);
    mem_free(buf1);
    mem_free(buf2);
    return sum;
}
