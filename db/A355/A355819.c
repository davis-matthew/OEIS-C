/*
 * A355819  Dirichlet inverse of A270419, denominator of the rational number
 *          obtained when the exponents in prime factorization of n are
 *          reinterpreted as alternating binary sums (A065620).
 * https://oeis.org/A355819
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, mult
 * Formula:   multiplicative, the Dirichlet inverse of A270419; at prime powers
 *            g(p^0) = 1, g(p^e) = -sum_{k=1..e} f(p^k) g(p^(e-k)), with f(p^k)
 *            = A270419(p^k) = p^max(0, -A065620(k)) and A065620(k) the
 *            alternating sum of the set bits of k from the lowest (+, -, +, ...)
 * Range:     i8 n <= 511, i16 n <= 16383, i32 n <= 16383, i64 n <= 16383,
 *            i128 n <= 16383, big any n
 * Validated: full, pass, 16383 terms through n = 16383 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* The old code used a closed form for the inverse at prime powers that fails from e = 7 (a(128) = -4, not -35). */
static seq_t ipow_s(seq_t b, uint64_t e)
{
    seq_t r = 1;
    while (e) { if (e & 1) r *= b; b *= b; e >>= 1; }
    return r;
}

static int64_t A355819_alt(uint64_t k)      /* A065620 */
{
    int64_t s = 0, sg = 1;
    unsigned b;
    for (b = 0; b < 64; b++)
        if (k >> b & 1) { s += sg * (int64_t)((uint64_t)1 << b); sg = -sg; }
    return s;
}

static seq_t A355819_pp(seq_t p, uint64_t e)
{
    seq_t g[64];
    uint64_t i, k;
    g[0] = 1;
    for (i = 1; i <= e; i++) {
        seq_t s = 0;
        for (k = 1; k <= i; k++) {
            int64_t v = A355819_alt(k);
            s += (v < 0 ? ipow_s(p, (uint64_t)(-v)) : (seq_t)1) * g[i - k];
        }
        g[i] = (seq_t)0 - s;
    }
    return g[e];
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n, P;
    seq_t r = 1;
    if (n < 1) return (seq_t)0;
    for (P = 2; m > 1; P = (P == 2 ? 3 : P + 2)) {
        uint64_t e = 0;
        if (P > m / P) P = m;                 /* what is left is prime */
        while (m % P == 0) { m /= P; e++; }
        if (e) {
            seq_t p = (seq_t)P;
            r *= A355819_pp(p, e);
        }
    }
    return r;
}
