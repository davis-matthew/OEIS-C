/*
 * A327026  a(n) = (1/n) Sum_{k=0..n} Sum_{d|n} phi(d) A241171(n/d, k) for n
 *          >= 1, a(0) = 1.
 * https://oeis.org/A327026
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (1/n) Sum_{k=0..n} Sum_{d|n} phi(d) A241171(n/d, k), a(0)
 *            = 1; A241171 rows by T(n,1)=1,
 *            T(n,k)=k*(2k-1)*T(n-1,k-1)+k^2*T(n-1,k)
 * Range:     u8 n <= 3, u16 n <= 4, u32 n <= 7, u64 n <= 11, u128 n <= 16,
 *            big any n
 * Validated: partial, pass, 17 terms through n = 16 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static idx_t A327026_phi(idx_t m)
{
    idx_t r = m;
    for (idx_t p = 2; p * p <= m; ++p) {
        if (m % p == 0) {
            while (m % p == 0) m /= p;
            r -= r / p;
        }
    }
    if (m > 1) r -= r / m;
    return r;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    seq_t *row = mem_new(seq_t, (n + 2));
    seq_t *S = mem_new(seq_t, (n + 2));
    row[1] = 1;
    S[1] = 1;
    for (idx_t m = 2; m <= n; ++m) {
        for (idx_t k = m; k >= 2; --k) {
            seq_t m1 = (seq_t)k * (seq_t)(2 * k - 1);
            seq_t m2 = (seq_t)k * (seq_t)k;
            row[k] = row[k - 1] * m1 + row[k] * m2;
        }
        row[1] = 1;
        seq_t s = 0;
        for (idx_t k = 1; k <= m; ++k) s += row[k];
        S[m] = s;
    }
    seq_t total = 0;
    for (idx_t d = 1; d <= n; ++d) {
        if (n % d == 0) {
            total += (seq_t)A327026_phi(d) * S[n / d];
        }
    }
    total = total / (seq_t)n;
    mem_free(row);
    mem_free(S);
    return total;
}
