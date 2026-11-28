/*
 * A026717  T(2n,n-2), T given by A026714.
 * https://oeis.org/A026717
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n,n-2) where T is A026714: T(n,0)=T(n,n)=1; for
 *            1<=k<=n-1, T(n,k)=T(n-1,k-1)+T(n-1,k), plus T(n-2,k-1) if k is
 *            floor((n-1)/2), floor(n/2) or floor((n+2)/2)
 * Range:     u8 n <= 4, u16 n <= 8, u32 n <= 14, u64 n <= 22, u128 n <= 22,
 *            big any n
 * Validated: partial, pass, 21 terms through n = 22 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    long long R = 2 * (long long)n;
    long long K = (long long)n - 2;
    size_t sz = (size_t)R + 2;
    seq_t *p2 = mem_new(seq_t, sz);
    seq_t *p1 = mem_new(seq_t, sz);
    seq_t *cur = mem_new(seq_t, sz);
    seq_t res;

    p2[0] = (seq_t)1;
    p1[0] = (seq_t)1;
    p1[1] = (seq_t)1;

    for (long long i = 2; i <= R; ++i) {
        long long h1 = (i - 1) / 2, h2 = i / 2, h3 = (i + 2) / 2;
        cur[0] = (seq_t)1;
        cur[i] = (seq_t)1;
        for (long long j = 1; j < i; ++j) {
            seq_t v = p1[j - 1] + p1[j];
            if (j == h1 || j == h2 || j == h3) v += p2[j - 1];
            cur[j] = v;
        }
        seq_t *t = p2;
        p2 = p1;
        p1 = cur;
        cur = t;
    }
    res = p1[K];
    mem_free(p2);
    mem_free(p1);
    mem_free(cur);
    return res;
}
