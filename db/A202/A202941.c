/*
 * A202941  For n>=0, let n!^(2)=A202367(n+1) and, for 0<=m<=n,
 *          C^(2)(n,m)=n!^(2)/(m!^(2)*(n-m)!^(2)). The sequence gives triangle
 *          of numbers C^(2)(n,m) with rows of length n+1.
 * https://oeis.org/A202941
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = F(r)/(F(m)*F(r-m)) where n = r(r+1)/2 + m, 0<=m<=r,
 *            F(k)=A202367(k+1)=Product_{primes p} p^(Sum_{j>=0}
 *            floor(k/(ceil((p-1)/2)*p^j)))
 * Range:     u8 n <= 21, u16 n <= 35, u32 n <= 35, u64 n <= 35, u128 n <= 35,
 *            big any n
 * Validated: partial, pass, 36 terms through n = 35 (2026-11-21)
 * Helpers:   ipow
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include "../utils/ipow.h"

static idx_t A202941_e(idx_t k, idx_t p)
{
    idx_t t = (p == 2) ? (idx_t)1 : (p - 1) / 2;
    idx_t sum = 0;
    idx_t pw = 1;
    while (pw <= k / t) {
        sum += k / (t * pw);
        if (pw > k / p) break;
        pw *= p;
    }
    return sum;
}

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) r++;
    idx_t m = n - r * (r + 1) / 2;
    if (m == 0 || m == r) return (seq_t)1;

    idx_t limit = 2 * r + 1;
    bool *comp = (bool *)malloc((size_t)(limit + 1));
    if (!comp) return (seq_t)0;
    for (idx_t i = 0; i <= limit; ++i) comp[i] = false;
    for (idx_t p = 2; p * p <= limit; ++p) {
        if (!comp[p]) {
            for (idx_t k = p * p; k <= limit; k += p) comp[k] = true;
        }
    }

    seq_t ans = (seq_t)1;
    for (idx_t p = 2; p <= limit; ++p) {
        if (comp[p]) continue;
        idx_t d = A202941_e(r, p) - A202941_e(m, p) - A202941_e(r - m, p);
        if (d > 0) ans *= ipow((seq_t)p, (seq_t)d);
    }
    free(comp);
    return ans;
}
