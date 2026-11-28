/*
 * A026964  a(n) = Sum_{k=0..n-3} T(n,k) * T(n,k+3), with T given by A026626.
 * https://oeis.org/A026964
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n-3} T(n,k)*T(n,k+3), with T(n,0)=T(n,n)=1,
 *            T(n,1)=T(n,n-1)=floor(3n/2), T(n,k)=T(n-1,k-1)+T(n-1,k) for
 *            2<=k<=n-2 (A026626)
 * Range:     u8 n <= 5, u16 n <= 9, u32 n <= 17, u64 n <= 33, u128 n <= 65,
 *            big any n
 * Validated: full, pass, 998 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 3) return (seq_t)0;
    seq_t *t = mem_new(seq_t, (size_t)(n + 1));
    if (!t) return (seq_t)0;
    t[0] = (seq_t)1;
    for (idx_t i = 1; i <= n; ++i) {
        if (i >= 4) {
            for (idx_t k = i - 2; k >= 2; --k) {
                t[k] = t[k - 1] + t[k];
            }
        }
        seq_t v = (seq_t)(i + i / 2);
        t[1] = v;
        t[i - 1] = v;
        t[0] = (seq_t)1;
        t[i] = (seq_t)1;
    }
    seq_t s = (seq_t)0;
    for (idx_t k = 0; k + 3 <= n; ++k) {
        s += t[k] * t[k + 3];
    }
    mem_free(t);
    return s;
}
