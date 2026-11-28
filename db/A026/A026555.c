/*
 * A026555  a(n) = T(n, n-2), T given by A026552. Also a(n) = number of
 *          integer strings s(0), ..., s(n) counted by T, such that s(n) = 2.
 * https://oeis.org/A026555
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n, n-2), T = A026552: T(n,0)=T(n,2n)=1,
 *            T(n,1)=T(n,2n-1)=floor(n/2+1) for even n>=2,
 *            T(n,k)=T(n-1,k-2)+T(n-1,k-1)+T(n-1,k) for even n,
 *            T(n,k)=T(n-1,k-2)+T(n-1,k) for odd n; T(0,0)=1, T(1,k)=1
 * Range:     u8 n <= 8, u16 n <= 14, u32 n <= 27, u64 n <= 52, u128 n <= 102,
 *            big any n
 * Validated: full, pass, 999 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    size_t cap = 2 * N + 3;
    seq_t *prev = mem_new(seq_t, cap);
    seq_t *cur  = mem_new(seq_t, cap);
    size_t r, i;

    /* row 1 */
    prev[0] = 1; prev[1] = 1; prev[2] = 1;
    if (N == 1) {
        seq_t res = prev[0];
        mem_free(prev); mem_free(cur);
        return res;
    }
    for (r = 2; r <= N; ++r) {
        size_t len = 2 * r + 1;
        size_t plen = 2 * (r - 1) + 1;
        for (i = 0; i < len; ++i) {
            seq_t v;
            if (i == 0 || i == len - 1) {
                v = 1;
            } else if ((r & 1) == 0 && (i == 1 || i == len - 2)) {
                v = (seq_t)(r / 2 + 1);
            } else {
                v = 0;
                if (i >= 2 && i - 2 < plen) v += prev[i - 2];
                if ((r & 1) == 0 && i - 1 < plen) v += prev[i - 1];
                if (i < plen) v += prev[i];
            }
            cur[i] = v;
        }
        seq_t *t = prev; prev = cur; cur = t;
    }
    seq_t res = prev[N - 2];
    mem_free(prev);
    mem_free(cur);
    return res;
}
