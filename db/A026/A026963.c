/*
 * A026963  a(n) = Sum_{k=0..n-2} T(n,k) * T(n,k+2), with T given by A026626.
 * https://oeis.org/A026963
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n-2} T(n,k)*T(n,k+2), with T = A026626:
 *            T(n,0)=T(n,n)=1, T(n,1)=T(n,n-1)=floor(3n/2),
 *            T(n,k)=T(n-1,k-1)+T(n-1,k) for 2<=k<=n-2
 * Range:     u8 n <= 5, u16 n <= 9, u32 n <= 17, u64 n <= 33, u128 n <= 65,
 *            big any n
 * Validated: full, pass, 999 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    seq_t *r = mem_new(seq_t, (size_t)(n + 2));
    if (!r) return 0;
    for (idx_t i = 0; i <= n; ++i) {
        if (i >= 4) {
            for (idx_t k = i - 2; k >= 2; --k)
                r[k] = r[k - 1] + r[k];
        }
        seq_t v = (seq_t)(3 * i / 2);
        r[0] = (seq_t)1;
        if (i >= 1) {
            r[1] = v;
            r[i - 1] = v;
        }
        r[i] = (seq_t)1;
    }
    seq_t s = 0;
    for (idx_t k = 0; k + 2 <= n; ++k)
        s += r[k] * r[k + 2];
    mem_free(r);
    return s;
}
