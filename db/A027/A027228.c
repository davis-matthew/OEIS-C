/*
 * A027228  a(n) = Sum_{k=0..n} (k+1) * A026747(n, n-k).
 * https://oeis.org/A027228
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} (k+1)*T(n,n-k), where T = A026747 triangle:
 *            T(n,0)=T(n,n)=1; for n>=2, 1<=k<=n-1:
 *            T(n,k)=T(n-1,k-1)+T(n-2,k-1)+T(n-1,k) if n even and k<=n/2, else
 *            T(n,k)=T(n-1,k-1)+T(n-1,k)
 * Range:     u8 n <= 5, u16 n <= 11, u32 n <= 25, u64 n <= 27, u128 n <= 27,
 *            big any n
 * Validated: partial, pass, 28 terms through n = 27 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t sz = n + 2;
    seq_t *p2 = mem_new(seq_t, sz);
    seq_t *p1 = mem_new(seq_t, sz);
    seq_t *cur = mem_new(seq_t, sz);
    seq_t result = 0;

    for (idx_t r = 0; r <= n; ++r) {
        if (r == 0) {
            cur[0] = 1;
        } else if (r == 1) {
            cur[0] = 1;
            cur[1] = 1;
        } else {
            cur[0] = 1;
            cur[r] = 1;
            for (idx_t k = 1; k + 1 <= r; ++k) {
                if ((r & 1) == 0 && k <= r / 2) {
                    cur[k] = p1[k - 1] + p2[k - 1] + p1[k];
                } else {
                    cur[k] = p1[k - 1] + p1[k];
                }
            }
        }
        if (r == n) {
            for (idx_t j = 0; j <= n; ++j) {
                result += (seq_t)(n - j + 1) * cur[j];
            }
            break;
        }
        seq_t *tmp = p2;
        p2 = p1;
        p1 = cur;
        cur = tmp;
    }

    mem_free(p2);
    mem_free(p1);
    mem_free(cur);
    return result;
}
