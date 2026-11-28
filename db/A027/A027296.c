/*
 * A027296  a(n) = Sum_{k=0..floor((n-1)/2)} T(n,k) * T(n,k+2), with T given
 *          by A026022.
 * https://oeis.org/A027296
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..floor((n-1)/2)} T(n,k)*T(n,k+2), T = A026022
 *            triangle (T(n,0)=1; T(n,k)=C(n,k) for n<=3; for n>=4
 *            T(n,k)=T(n-1,k-1)+T(n-1,k), k=1..floor((n+2)/2), and
 *            T(n,(n+3)/2)=T(n-1,(n+1)/2) for odd n)
 * Range:     u8 n <= 5, u16 n <= 9, u32 n <= 18, u64 n <= 27, u128 n <= 27,
 *            big any n
 * Validated: partial, pass, 26 terms through n = 27 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    if (n < 2) return 0;
    idx_t sz = n + 6;
    seq_t *t = mem_new(seq_t, sz);
    t[0] = 1;
    for (idx_t r = 1; r <= n; ++r) {
        if (r <= 3) {
            for (idx_t k = r; k >= 1; --k) t[k] = t[k - 1] + t[k];
        } else {
            idx_t f = (r + 2) / 2;
            if (r & 1) t[f + 1] = t[f];
            for (idx_t k = f; k >= 1; --k) t[k] = t[k - 1] + t[k];
        }
    }
    seq_t sum = 0;
    for (idx_t k = 0; k <= (n - 1) / 2; ++k) {
        sum += t[k] * t[k + 2];
    }
    mem_free(t);
    return sum;
}
