/*
 * A027298  a(n) = Sum_{k=0..m} (k+1) * A026022(n, k), where m=n for n=0,1 and
 *          m = floor((n+3)/2) for n >= 2.
 * https://oeis.org/A027298
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..m} (k+1)*T(n,k), m = n for n=0,1, m =
 *            floor((n+3)/2) for n>=2; T(n,0)=1, T(n,k)=T(n-1,k-1)+T(n-1,k)
 *            for 1<=k<=m (entries outside a row are 0)
 * Range:     u8 n <= 6, u16 n <= 13, u32 n <= 28, u64 n <= 28, u128 n <= 28,
 *            big any n
 * Validated: partial, pass, 29 terms through n = 28 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static idx_t A027298_m(idx_t n) {
    if (n < 2) return n;
    return (n + 3) / 2;
}

seq_t a(idx_t n) {
    idx_t sz = n + 4;
    seq_t *r = mem_new(seq_t, sz);
    r[0] = 1;
    for (idx_t i = 1; i <= n; ++i) {
        idx_t m = A027298_m(i);
        for (idx_t k = m; k >= 1; --k) {
            r[k] = r[k] + r[k - 1];
        }
    }
    idx_t m = A027298_m(n);
    seq_t sum = 0;
    for (idx_t k = 0; k <= m; ++k) {
        sum += ((seq_t)k + 1) * r[k];
    }
    mem_free(r);
    return sum;
}
