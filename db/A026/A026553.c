/*
 * A026553  a(n) = T(n,n), T given by A026552. Also a(n) is the number of
 *          integer strings s(0),...,s(n) counted by T, such that s(n)=0.
 * https://oeis.org/A026553
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n,n), where T is A026552: T(0,0)=1; T(1,k)=1 for
 *            k=0..2; for n>=2, T(n,0)=T(n,2n)=1,
 *            T(n,1)=T(n,2n-1)=floor(n/2)+1 for even n, otherwise
 *            T(n,k)=T(n-1,k-2)+T(n-1,k-1)+T(n-1,k) for even n and
 *            T(n-1,k-2)+T(n-1,k) for odd n
 * Range:     u8 n <= 7, u16 n <= 14, u32 n <= 27, u64 n <= 52, u128 n <= 102,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)1;
    size_t N = (size_t)n;
    size_t cap = 2 * N + 3;
    seq_t *prev = mem_new(seq_t, cap);
    seq_t *cur  = mem_new(seq_t, cap);
    prev[0] = prev[1] = prev[2] = (seq_t)1;   /* row 1 */
    for (size_t r = 2; r <= N; ++r) {
        size_t len = 2 * r + 1;
        for (size_t i = 0; i < len; ++i) {
            if (i == 0 || i == len - 1) { cur[i] = (seq_t)1; continue; }
            if ((r & 1) == 0) {
                if (i == 1 || i == len - 2) { cur[i] = (seq_t)(r / 2 + 1); continue; }
                seq_t s = prev[i] + prev[i - 1];
                if (i >= 2) s += prev[i - 2];
                cur[i] = s;
            } else {
                seq_t s = prev[i];
                if (i >= 2) s += prev[i - 2];
                cur[i] = s;
            }
        }
        seq_t *t = prev; prev = cur; cur = t;
    }
    seq_t res = prev[N];
    mem_free(prev);
    mem_free(cur);
    return res;
}
