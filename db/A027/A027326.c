/*
 * A027326  a(n) = Sum_{k=0..m} (k+1) * A026120(n, k), where m=0 for n=0,1;
 *          m=n for n >= 2.
 * https://oeis.org/A027326
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n+1} (k+1)*T(n,k), where T is the row-n data of
 *            A026120: T(n,0)=1, T(n,1)=n-1,
 *            T(n,j)=T(n-1,j-2)+T(n-1,j-1)+T(n-1,j) (2<=j<=n),
 *            T(n,n+1)=T(n-1,n-1)+T(n-1,n); rows 0: [1,0], 1: [1,1,0]. a(0)=1,
 *            a(1)=3
 * Range:     u8 n <= 4, u16 n <= 9, u32 n <= 18, u64 n <= 26, u128 n <= 26,
 *            big any n
 * Validated: partial, pass, 27 terms through n = 26 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)1;
    size_t N = (size_t)n;
    seq_t *r = mem_new(seq_t, N + 3);
    seq_t *nr = mem_new(seq_t, N + 3);
    r[0] = 1; r[1] = 1; r[2] = 0;
    for (size_t i = 2; i <= N; ++i) {
        nr[0] = 1;
        nr[1] = (seq_t)(i - 1);
        for (size_t j = 2; j <= i; ++j)
            nr[j] = r[j - 2] + r[j - 1] + r[j];
        nr[i + 1] = r[i - 1] + r[i];
        seq_t *t = r; r = nr; nr = t;
    }
    seq_t sum = 0;
    for (size_t k = 0; k <= N + 1; ++k)
        sum += (seq_t)(k + 1) * r[k];
    mem_free(r);
    mem_free(nr);
    return sum;
}
