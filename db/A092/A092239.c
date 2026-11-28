/*
 * A092239  Number of orbits of length n under the map whose periodic points
 *          are counted by A061693.
 * https://oeis.org/A092239
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (1/n)*Sum_{d|n} mu(d)*b(n/d), where b(m) = A061693(m) =
 *            (1/2)*Sum_{k=1}^{m-1} binomial(m,k)^3
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 12, u64 n <= 20, u128 n <= 20,
 *            big any n
 * Validated: partial, pass, 20 terms through n = 20 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

static seq_t A092239_b(idx_t m)
{
    if (m <= 1)
        return 0;
    seq_t sum = 0;
    seq_t binom = 1;
    for (idx_t k = 1; k < m; ++k) {
        binom = (binom * (seq_t)(m - k + 1)) / (seq_t)k;
        seq_t cube = binom * binom;
        cube *= binom;
        sum += cube;
    }
    return sum / 2;
}

/* mobius of small index d via trial division */
static int A092239_mu(idx_t d)
{
    int r = 1;
    for (idx_t p = 2; p * p <= d; ++p) {
        if (d % p == 0) {
            d /= p;
            if (d % p == 0)
                return 0;
            r = -r;
        }
    }
    if (d > 1)
        r = -r;
    return r;
}

seq_t a(idx_t n)
{
    if (n < 1)
        return 0;
    seq_t pos = 0, neg = 0;
    for (idx_t d = 1; d <= n; ++d) {
        if (n % d != 0)
            continue;
        int mu = A092239_mu(d);
        if (mu == 0)
            continue;
        seq_t v = A092239_b(n / d);
        if (mu > 0)
            pos += v;
        else
            neg += v;
    }
    return (pos - neg) / (seq_t)n;
}
