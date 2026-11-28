/*
 * A026548  a(n) = T(n,0) + T(n,1) + ... + T(n,n), T given by A026536.
 * https://oeis.org/A026548
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} T(n,k), T the irregular triangle A026536
 *            (T(i,0)=T(i,2i)=1, T(i,1)=T(i,2i-1)=floor(i/2); for even i the
 *            interior is T(i-1,j-2)+T(i-1,j-1)+T(i-1,j), for odd i it is
 *            T(i-1,j-2)+T(i-1,j))
 * Range:     u8 n <= 7, u16 n <= 13, u32 n <= 25, u64 n <= 50, u128 n <= 99,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t len = 2 * n + 1;
    seq_t *prev = mem_new(seq_t, len);
    seq_t *cur = mem_new(seq_t, len);
    for (idx_t i = 0; i <= n; ++i) {
        cur[0] = (seq_t)1;
        cur[2 * i] = (seq_t)1;
        if (i >= 1) {
            seq_t half = (seq_t)(i / 2);
            cur[1] = half;
            cur[2 * i - 1] = half;
        }
        if (i >= 2) {
            if ((i & 1) == 0) {
                for (idx_t j = 2; j + 2 <= 2 * i; ++j)
                    cur[j] = prev[j - 2] + prev[j - 1] + prev[j];
            } else {
                for (idx_t j = 2; j + 2 <= 2 * i; ++j)
                    cur[j] = prev[j - 2] + prev[j];
            }
        }
        if (i < n) {
            seq_t *t = prev;
            prev = cur;
            cur = t;
        }
    }
    seq_t s = (seq_t)0;
    for (idx_t k = 0; k <= n; ++k)
        s += cur[k];
    mem_free(prev);
    mem_free(cur);
    return s;
}
