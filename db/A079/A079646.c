/*
 * A079646  A congruence property: a(n) = (A248586(p)-5)/(4*p) where p is the
 *          n-th prime.
 * https://oeis.org/A079646
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (A248586(p)-5)/(4*p), p = prime(n), where A248586(m) =
 *            Sum_{i=0..m} C(m,i)*C(2i,i)^2. Since C(2i,i) = 2*C(2i-1,i),
 *            (A248586(p)-5)/4 = S(p) with S(p) = Sum_{i=1..p}
 *            C(p,i)*C(2i-1,i)^2 - 1, so a(n) = S(p)/p. Fixed-width build:
 *            S(p) mod 2^w is built from Pascal's triangle, then multiplied
 *            by...
 * Range:     u8 n <= 2, u16 n <= 3, u32 n <= 4, u64 n <= 7, u128 n <= 11,
 *            big any n
 * Validated: full, pass, 141 terms through n = 141 (2026-11-26)
 * Helpers:   mem, nth_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"
#include "../utils/nth_prime.h"

static seq_t A079646_mulw(seq_t x, seq_t y)
{
    if (sizeof(seq_t) < sizeof(unsigned))
        return (seq_t)((unsigned)x * (unsigned)y);
    return (seq_t)(x * y);
}

static bool A079646_is_fixed_width(void)
{
    seq_t x = 1;
    for (int k = 0; k < 200; k++) x = (seq_t)(x + x);
    return x == 0;
}

static seq_t A248586_b(uint64_t m)
{
    seq_t x0 = 1, x1 = 5, x2 = 45;
    if (m == 0) return x0;
    if (m == 1) return x1;
    if (m == 2) return x2;
    for (uint64_t k = 3; k <= m; k++) {
        seq_t K = (seq_t)k;
        seq_t t1 = ((seq_t)19 * K * K - (seq_t)19 * K + (seq_t)5) * x2;
        seq_t t2 = (seq_t)35 * (K - 1) * (K - 1) * x1;
        seq_t t3 = (seq_t)17 * (K - 1) * (K - 2) * x0;
        seq_t nx = (t1 + t3 - t2) / (K * K);
        x0 = x1; x1 = x2; x2 = nx;
    }
    return x2;
}

seq_t a(idx_t n)
{
    uint64_t p = nth_prime(n);

    if (!A079646_is_fixed_width()) {
        seq_t v = A248586_b(p);
        return (v - 5) / ((seq_t)4 * (seq_t)p);
    }

    /* Fixed width: compute S(p) mod 2^w via Pascal's triangle */
    uint64_t R = 2 * p - 1;
    seq_t *c  = mem_new(seq_t, (size_t)(R + 2));
    seq_t *cp = mem_new(seq_t, (size_t)(p + 1));
    seq_t *cb = mem_new(seq_t, (size_t)(p + 1));
    c[0] = 1;
    for (uint64_t r = 1; r <= R; r++) {
        for (uint64_t j = r; j >= 1; j--)
            c[j] = (seq_t)(c[j] + c[j - 1]);
        if (r == p)
            for (uint64_t i = 0; i <= p; i++) cp[i] = c[i];
        if (r & 1) {
            uint64_t i = (r + 1) / 2;
            if (i <= p) cb[i] = c[i];
        }
    }
    if (p == 1) cp[1] = 1;

    seq_t S = 0;
    for (uint64_t i = 1; i <= p; i++)
        S = (seq_t)(S + A079646_mulw(cp[i], A079646_mulw(cb[i], cb[i])));
    S = (seq_t)(S - 1);

    mem_free(c);
    mem_free(cp);
    mem_free(cb);

    if ((p & 1) == 0)          /* p = 2: values are tiny, exact division */
        return (seq_t)(S / (seq_t)p);

    /* inverse of odd p modulo 2^w by Newton iteration */
    seq_t P = (seq_t)p;
    seq_t inv = P;
    for (int k = 0; k < 8; k++)
        inv = A079646_mulw(inv, (seq_t)((seq_t)2 - A079646_mulw(P, inv)));
    return A079646_mulw(S, inv);
}
