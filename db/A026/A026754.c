/*
 * A026754  a(n) = Sum{k=0..n} T(n,k), T given by A026747.
 * https://oeis.org/A026754
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} T(n,k), T = A026747: T(n,0)=T(n,n)=1; for
 *            1<=k<=n-1, T(n,k) = T(n-1,k-1)+T(n-2,k-1)+T(n-1,k) if n even and
 *            k<=n/2, else T(n-1,k-1)+T(n-1,k)
 * Range:     u8 n <= 7, u16 n <= 14, u32 n <= 28, u64 n <= 56, u128 n <= 111,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    seq_t *p2 = mem_new(seq_t, N + 2);
    seq_t *p1 = mem_new(seq_t, N + 2);
    seq_t *cur = mem_new(seq_t, N + 2);
    seq_t sum = 1;
    if (!p2 || !p1 || !cur) abort();
    p1[0] = 1; /* row 0 */
    for (size_t r = 1; r <= N; ++r) {
        cur[0] = 1;
        cur[r] = 1;
        for (size_t k = 1; k + 1 <= r; ++k) {
            if ((r & 1) == 0 && k <= r / 2)
                cur[k] = p1[k - 1] + p2[k - 1] + p1[k];
            else
                cur[k] = p1[k - 1] + p1[k];
        }
        if (r == N) {
            sum = 0;
            for (size_t k = 0; k <= r; ++k) sum += cur[k];
            break;
        }
        seq_t *t = p2; p2 = p1; p1 = cur; cur = t;
    }
    if (N == 0) sum = 1;
    mem_free(p2);
    mem_free(p1);
    mem_free(cur);
    return sum;
}
