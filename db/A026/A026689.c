/*
 * A026689  a(n) = T(n,0) + T(n,1) + ... + T(n,[ n/2 ]), T given by A026681.
 * https://oeis.org/A026689
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..floor(n/2)} T(n,k), T = A026681:
 *            T(n,0)=T(n,n)=1; for 1<=k<=n-1, T(n,k)=T(n-1,k-1)+T(n-1,k) if k
 *            or n-k is even and <= 2*floor(n/4), else
 *            T(n-1,k-1)+T(n-2,k-1)+T(n-1,k)
 * Range:     u8 n <= 7, u16 n <= 14, u32 n <= 28, u64 n <= 29, u128 n <= 29,
 *            big any n
 * Validated: partial, pass, 30 terms through n = 29 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    seq_t *r[3];
    for (int i = 0; i < 3; i++) r[i] = mem_new(seq_t, N + 2);

    r[0][0] = 1;
    if (N >= 1) {
        r[1][0] = 1;
        r[1][1] = 1;
    }
    for (size_t m = 2; m <= N; m++) {
        seq_t *cur = r[m % 3];
        seq_t *p1 = r[(m + 2) % 3];
        seq_t *p2 = r[(m + 1) % 3];
        size_t M = 2 * (m / 4);
        cur[0] = 1;
        cur[m] = 1;
        for (size_t k = 1; k < m; k++) {
            bool cond = false;
            if ((k & 1U) == 0 && k <= M) cond = true;
            else if (((m - k) & 1U) == 0 && (m - k) <= M) cond = true;
            if (cond)
                cur[k] = p1[k - 1] + p1[k];
            else
                cur[k] = p1[k - 1] + p2[k - 1] + p1[k];
        }
    }

    seq_t s = 0;
    seq_t *row = r[N % 3];
    for (size_t k = 0; k <= N / 2; k++) s += row[k];

    for (int i = 0; i < 3; i++) mem_free(r[i]);
    return s;
}
