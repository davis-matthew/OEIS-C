/*
 * A347666  E.g.f.: exp( exp(x) * (1 + x + x^2 / 2 + x^3 / 6) - 1 ).
 * https://oeis.org/A347666
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 1; a(n) = Sum_{k=1..n} binomial(n-1,k-1) * A000125(k) *
 *            a(n-k), where A000125(k) = C(k+1,3) + k + 1
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 11, u64 n <= 19, u128 n <= 21,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 21 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include "../utils/mem.h"

static seq_t A000125_a(idx_t n)
{
    idx_t x, y, z;
    seq_t r;
    if (n < 2)
        return (seq_t)n + 1;
    x = n + 1;
    y = n;
    z = n - 1;
    if (x % 2 == 0) x /= 2; else y /= 2;
    if (x % 3 == 0) x /= 3;
    else if (y % 3 == 0) y /= 3;
    else z /= 3;
    r = (seq_t)x;
    r *= (seq_t)y;
    r *= (seq_t)z;
    r += (seq_t)n;
    r += 1;
    return r;
}

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    seq_t *f = mem_new(seq_t, N + 2);
    seq_t *row = mem_new(seq_t, N + 2);
    seq_t res;
    size_t m, k, j;
    f[0] = 1;
    row[0] = 1; /* C(0,.) */
    for (m = 1; m <= N; m++) {
        seq_t s = 0;
        for (k = 1; k <= m; k++) {
            seq_t t = row[k - 1];
            t *= A000125_a((idx_t)k);
            t *= f[m - k];
            s += t;
        }
        f[m] = s;
        for (j = m; j >= 1; j--)
            row[j] += row[j - 1];
    }
    res = f[N];
    mem_free(f);
    mem_free(row);
    return res;
}
