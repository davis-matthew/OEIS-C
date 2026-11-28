/*
 * A128522  A054525 * A128174 * A000012.
 * https://oeis.org/A128522
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T = A054525 * A128174 * A000012 (lower triangular matrices),
 *            read by rows; T(n,k) = Sum_{i|n, i>=k} mu(n/i) *
 *            (floor((i-k)/2)+1)
 * Range:     u8 n <= 55, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A128522_mu(idx_t x)
{
    int mu = 1;
    idx_t t = x;
    for (idx_t p = 2; p * p <= t; ++p) {
        if (t % p == 0) {
            t /= p;
            if (t % p == 0) return 0;
            mu = -mu;
        }
    }
    if (t > 1) mu = -mu;
    return mu;
}

static void A128522_term(idx_t r, idx_t c, idx_t i, seq_t *pos, seq_t *neg)
{
    if (i < c) return;
    int mu = A128522_mu(r / i);
    if (mu == 0) return;
    seq_t v = (seq_t)((i - c) / 2 + 1);
    if (mu > 0) *pos += v; else *neg += v;
}

seq_t a(idx_t n)
{
    idx_t r = 1;
    while ((r * (r + 1)) / 2 < n) ++r;
    idx_t c = n - (r * (r - 1)) / 2;

    seq_t pos = 0, neg = 0;
    for (idx_t d = 1; d * d <= r; ++d) {
        if (r % d != 0) continue;
        A128522_term(r, c, d, &pos, &neg);
        idx_t e = r / d;
        if (e != d) A128522_term(r, c, e, &pos, &neg);
    }
    return pos - neg;
}
