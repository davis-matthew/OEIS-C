/*
 * A191493  Binomial row sums of triangle A191490.
 * https://oeis.org/A191493
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} binomial(n,k)*T(n,k), where T is A191490:
 *            T(r,0)=1, T(0,0)=1, T(r,k)=T(r-1,k)+(r-1)*T(r-1,k-1) for
 *            1<=k<=r-1, T(r,r)=(r-1)*T(r-1,r-1)+1
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 10, u64 n <= 17, u128 n <= 30,
 *            big any n
 * Validated: full, pass, 65 terms through n = 64 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    seq_t *t = mem_new(seq_t, (size_t)n + 1);
    t[0] = (seq_t)1;
    for (idx_t r = 1; r <= n; ++r) {
        seq_t m = (seq_t)(r - 1);
        t[r] = m * t[r - 1] + (seq_t)1;
        for (idx_t k = r - 1; k >= 1; --k) {
            t[k] = t[k] + m * t[k - 1];
        }
    }
    seq_t sum = (seq_t)0;
    seq_t c = (seq_t)1;
    for (idx_t k = 0; k <= n; ++k) {
        sum += c * t[k];
        if (k < n) {
            c = c * (seq_t)(n - k) / (seq_t)(k + 1);
        }
    }
    mem_free(t);
    return sum;
}
