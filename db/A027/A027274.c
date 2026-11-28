/*
 * A027274  a(n) = Sum_{k=0..2n-2} T(n,k) * T(n,k+2), with T given by A026552.
 * https://oeis.org/A027274
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..2n-2} T(n,k)*T(n,k+2), T = A026552 triangle
 *            (row n has 2n+1 entries): T(0,0)=1, T(1,k)=1; T(n,0)=T(n,2n)=1;
 *            even n: T(n,1)=T(n,2n-1)=n/2+1,
 *            T(n,k)=T(n-1,k-2)+T(n-1,k-1)+T(n-1,k); odd n:
 *            T(n,k)=T(n-1,k-2)+T(n-1,k)
 * Range:     u8 n <= 3, u16 n <= 7, u32 n <= 13, u64 n <= 25, u128 n <= 51,
 *            big any n
 * Validated: full, pass, 999 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t A027274_get(const seq_t *p, long long i, long long len)
{
    return (i >= 0 && i < len) ? p[i] : (seq_t)0;
}

seq_t a(idx_t n)
{
    long long N = (long long)n;
    size_t cap = (size_t)(2 * N + 3);
    seq_t *prev = mem_new(seq_t, cap);
    seq_t *cur = mem_new(seq_t, cap);
    long long r, i;
    long long plen;
    seq_t *row;

    prev[0] = 1;
    plen = 1;
    if (N >= 1) {
        prev[0] = 1; prev[1] = 1; prev[2] = 1;
        plen = 3;
    }
    for (r = 2; r <= N; ++r) {
        long long len = 2 * r + 1;
        for (i = 0; i < len; ++i) {
            if (i == 0 || i == len - 1) {
                cur[i] = 1;
            } else if ((r & 1) == 0 && (i == 1 || i == len - 2)) {
                cur[i] = (seq_t)(r / 2 + 1);
            } else {
                seq_t s = A027274_get(prev, i - 2, plen) + A027274_get(prev, i, plen);
                if ((r & 1) == 0) s += A027274_get(prev, i - 1, plen);
                cur[i] = s;
            }
        }
        {
            seq_t *t = prev; prev = cur; cur = t;
        }
        plen = len;
    }
    row = prev;
    seq_t total = 0;
    for (i = 0; i + 2 < plen; ++i) {
        total += row[i] * row[i + 2];
    }
    mem_free(prev);
    mem_free(cur);
    return total;
}
