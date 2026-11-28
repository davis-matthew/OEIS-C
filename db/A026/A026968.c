/*
 * A026968  a(n) = Sum_{k=0..n-2} T(n,k) * T(n,k+2), with T given by A026637.
 * https://oeis.org/A026968
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n-2} T(n,k)*T(n,k+2), T = A026637:
 *            T(n,0)=T(n,n)=1, T(n,1)=T(n,n-1)=floor((3n-1)/2),
 *            T(n,k)=T(n-1,k-1)+T(n-1,k) for 2<=k<=n-2
 * Range:     u8 n <= 5, u16 n <= 9, u32 n <= 17, u64 n <= 27, u128 n <= 27,
 *            big any n
 * Validated: partial, pass, 26 terms through n = 27 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    seq_t *prev = mem_new(seq_t, N + 2);
    seq_t *cur = mem_new(seq_t, N + 2);
    for (size_t r = 0; r <= N; ++r) {
        cur[0] = (seq_t)1;
        cur[r] = (seq_t)1;
        if (r >= 1) {
            seq_t v = ((seq_t)r * 3 - 1) / 2;
            cur[1] = v;
            cur[r - 1] = v;
            if (r == 1) cur[1] = (seq_t)1;
        }
        if (r >= 4) {
            for (size_t k = 2; k + 2 <= r; ++k)
                cur[k] = prev[k - 1] + prev[k];
        }
        if (r < N) {
            seq_t *t = prev; prev = cur; cur = t;
        }
    }
    seq_t s = (seq_t)0;
    if (N >= 2) {
        for (size_t k = 0; k + 2 <= N; ++k)
            s += cur[k] * cur[k + 2];
    }
    mem_free(prev);
    mem_free(cur);
    return s;
}
