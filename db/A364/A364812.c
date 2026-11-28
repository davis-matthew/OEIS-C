/*
 * A364812  Triangle of generalized binomial coefficients T(n,k) =
 *          ff(n)/(ff(k)*ff(n-k)) where ff(n) = A363838(n), the generalized
 *          factorial.
 * https://oeis.org/A364812
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = ff(n)/(ff(k)*ff(n-k)), ff(n) = Product_{b=2..n}
 *            b^(Sum_{i>=1} floor(n/b^i)); a(m) is the flattened triangle by
 *            rows. Computed via prime exponents of ff
 * Range:     u8 n <= 23, u16 n <= 57, u32 n <= 140, u64 n <= 310,
 *            u128 n <= 836, big any n
 * Validated: full, pass, 5151 terms through n = 5150 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static void A364812_exps(idx_t n, long long *e)
{
    for (idx_t b = 2; b <= n; ++b) {
        long long g = 0;
        idx_t d = n / b;
        while (d > 0) { g += (long long)d; d /= b; }
        idx_t x = b;
        for (idx_t p = 2; p * p <= x; ++p) {
            while (x % p == 0) { e[p] += g; x /= p; }
        }
        if (x > 1) e[x] += g;
    }
}

seq_t a(idx_t m)
{
    idx_t n = 0;
    while ((n + 1) * (n + 2) / 2 <= m) ++n;
    idx_t k = m - n * (n + 1) / 2;

    size_t sz = (size_t)n + 2;
    long long *en = (long long *)calloc(sz, sizeof(long long));
    long long *ek = (long long *)calloc(sz, sizeof(long long));
    long long *er = (long long *)calloc(sz, sizeof(long long));
    A364812_exps(n, en);
    A364812_exps(k, ek);
    A364812_exps(n - k, er);

    seq_t result = 1;
    for (idx_t p = 2; p <= n; ++p) {
        long long ex = en[p] - ek[p] - er[p];
        for (long long i = 0; i < ex; ++i) result *= (seq_t)p;
    }
    free(en); free(ek); free(er);
    return result;
}
