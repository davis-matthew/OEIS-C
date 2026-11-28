/*
 * A160166  Toothpick number A153006(n) minus generalized pentagonal number
 *          A001318(n).
 * https://oeis.org/A160166
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A153006(n) - A001318(n), where A153006 is the coefficient
 *            of x^n in x*(1+x)/(1-x) * Prod_{k>=1} (1 + x^(2^k-1) +
 *            2*x^(2^k)) and A001318(n) = m*(3m-1)/2 for m = 0, 1, -1, 2, -2,
 * Range:     i8 n <= 59, i16 n <= 997, i32 n <= 1000, i64 n <= 1000,
 *            i128 n <= 1000, big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t A153006_a(idx_t n)
{
    if (n == 0) return 0;

    idx_t degree = n - 1;
    size_t sz = (size_t)degree + 1;

    seq_t *coeff = mem_new(seq_t, sz);
    if (!coeff) return 0;
    coeff[0] = 1;

    {
        seq_t *next = mem_new(seq_t, sz);
        if (!next) { mem_free(coeff); return 0; }

        seq_t pref = 0;
        for (size_t i = 0; i < sz; ++i) {
            seq_t c = coeff[i];
            seq_t add = (i != 0) ? (seq_t)2 * pref : (seq_t)0;
            next[i] = c + add;
            pref += c;
        }
        mem_free(coeff);
        coeff = next;
    }

    for (size_t k = 1; ; ++k) {
        size_t p = (size_t)1 << k;
        if (p - 1 > (size_t)degree) break;

        size_t s1 = p - 1;
        size_t s2 = p;

        seq_t *next = mem_new(seq_t, sz);
        if (!next) { mem_free(coeff); return 0; }

        for (size_t i = 0; i < sz; ++i) {
            seq_t val = coeff[i];
            if (!val) continue;

            next[i] += val;
            if (i + s1 < sz) next[i + s1] += val;
            if (i + s2 < sz) next[i + s2] += val * (seq_t)2;
        }
        mem_free(coeff);
        coeff = next;
    }

    seq_t result = coeff[degree];
    mem_free(coeff);
    return result;
}

static seq_t A001318_a(idx_t n)
{
    if (n == 0) return 0;

    seq_t k;
    if (n & 1) {
        k = (seq_t)((n + 1) / 2);
        return k * (3 * k - 1) / 2;
    } else {
        k = (seq_t)(n / 2);
        return k * (3 * k + 1) / 2;
    }
}

seq_t a(idx_t n)
{
    return A153006_a(n) - A001318_a(n);
}
