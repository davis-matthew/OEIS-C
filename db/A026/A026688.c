/*
 * A026688  T(n,0) + T(n,1) + ... + T(n,n), T given by A026681.
 * https://oeis.org/A026688
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} T(n,k), T = A026681: T(n,0)=T(n,n)=1; for
 *            1<=k<=n-1, T(n,k)=T(n-1,k-1)+T(n-1,k) if k or n-k is 2h with
 *            1<=h<=floor(n/4), else T(n-1,k-1)+T(n-2,k-1)+T(n-1,k)
 * Range:     u8 n <= 6, u16 n <= 13, u32 n <= 27, u64 n <= 28, u128 n <= 28,
 *            big any n
 * Validated: partial, pass, 29 terms through n = 28 (2026-11-21)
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
    seq_t *p2 = mem_new(seq_t, (size_t)n + 2); /* row r-2 */
    seq_t *p1 = mem_new(seq_t, (size_t)n + 2); /* row r-1 */
    seq_t *p0 = mem_new(seq_t, (size_t)n + 2); /* row r   */
    seq_t total = 0;

    for (idx_t r = 0; r <= n; r++) {
        p0[0] = 1;
        p0[r] = 1;
        if (r >= 2) {
            idx_t M = 2 * (r / 4);
            for (idx_t k = 1; k < r; k++) {
                bool cond = false;
                if ((k % 2 == 0) && k <= M)
                    cond = true;
                else if (((r - k) % 2 == 0) && (r - k) <= M)
                    cond = true;
                if (cond)
                    p0[k] = p1[k - 1] + p1[k];
                else
                    p0[k] = p1[k - 1] + p2[k - 1] + p1[k];
            }
        }
        if (r == n) {
            for (idx_t k = 0; k <= r; k++)
                total += p0[k];
            break;
        }
        seq_t *t = p2;
        p2 = p1;
        p1 = p0;
        p0 = t;
    }

    mem_free(p2);
    mem_free(p1);
    mem_free(p0);
    return total;
}
