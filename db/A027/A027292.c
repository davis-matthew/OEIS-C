/*
 * A027292  a(n) = Sum_{k=0..m} (k+1) * A026009(n, m-k) where m =
 *          floor(n/2)+1.
 * https://oeis.org/A027292
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..m} (k+1)*A026009(n, m-k), m = floor(n/2)+1;
 *            a(0) = 1 (special case). A026009 triangle: T(r,0)=1, T(1,1)=1,
 *            T(r,k)=T(r-1,k-1)+T(r-1,k) for 1<=k<=floor((r+1)/2),
 *            T(r,r/2+1)=T(r-1,r/2) for even r
 * Range:     u8 n <= 7, u16 n <= 15, u32 n <= 30, u64 n <= 30, u128 n <= 30,
 *            big any n
 * Validated: partial, pass, 31 terms through n = 30 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)1;
    idx_t m = n / 2 + 1;
    seq_t *t = mem_new(seq_t, m + 2);   /* zeroed */
    t[0] = 1;
    for (idx_t r = 1; r <= n; ++r) {
        idx_t kmax = (r % 2 == 0) ? r / 2 + 1 : (r + 1) / 2;
        for (idx_t k = kmax; k >= 1; --k)
            t[k] = t[k] + t[k - 1];
    }
    seq_t sum = 0;
    for (idx_t k = 0; k <= m; ++k)
        sum += (seq_t)(k + 1) * t[m - k];
    mem_free(t);
    return sum;
}
