/*
 * A157637  Triangle, T(n, k, m) = 1 if (k=0 or k=n), otherwise (m*(n-k) +
 *          1)*T(n-1, k-1, m) + (m*k + 1)*T(n-1, k, m) + m*A157636(n,
 *          k)*T(n-2, k-1, m) for m = 1, read by rows.
 * https://oeis.org/A157637
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = 1 if k=0 or k=n, else (n-k+1)*T(n-1,k-1) +
 *            (k+1)*T(n-1,k) + A157636(n,k)*T(n-2,k-1), with A157636(n,k) =
 *            n*k*(n-k)/2; a(n) = T(r,k) for n = r*(r+1)/2 + k
 * Range:     u8 n <= 16, u16 n <= 30, u32 n <= 70, u64 n <= 177,
 *            u128 n <= 447, big any n
 * Validated: full, pass, 1326 terms through n = 1325 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    /* find row r with r*(r+1)/2 <= n */
    idx_t r = 0;
    {
        idx_t lo = 0, hi = 1;
        while ((unsigned __int128)hi * (hi + 1) / 2 <= n) hi *= 2;
        /* invariant: lo*(lo+1)/2 <= n < hi*(hi+1)/2 */
        while (hi - lo > 1) {
            idx_t mid = lo + (hi - lo) / 2;
            if ((unsigned __int128)mid * (mid + 1) / 2 <= n) lo = mid;
            else hi = mid;
        }
        r = lo;
    }
    idx_t k = n - (idx_t)((unsigned __int128)r * (r + 1) / 2);

    if (k == 0 || k == r) return (seq_t)1;

    size_t w = (size_t)r + 2;
    seq_t *p2 = mem_new(seq_t, w); /* row i-2 */
    seq_t *p1 = mem_new(seq_t, w); /* row i-1 */
    seq_t *cu = mem_new(seq_t, w); /* row i   */

    p1[0] = (seq_t)1; /* row 0 */
    for (idx_t i = 1; i <= r; i++) {
        cu[0] = (seq_t)1;
        cu[i] = (seq_t)1;
        for (idx_t j = 1; j < i; j++) {
            seq_t si = (seq_t)i, sj = (seq_t)j;
            seq_t A = si * sj * (si - sj) / 2;
            seq_t v = (si - sj + 1) * p1[j - 1] + (sj + 1) * p1[j];
            if (i >= 2) v += A * p2[j - 1];
            cu[j] = v;
        }
        seq_t *t = p2;
        p2 = p1;
        p1 = cu;
        cu = t;
    }
    seq_t res = p1[k];
    mem_free(p2);
    mem_free(p1);
    mem_free(cu);
    return res;
}
