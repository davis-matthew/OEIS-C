/*
 * A153007  Triangular number A000217(n) minus toothpick number A153006(n).
 * https://oeis.org/A153007
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000217(n) - A153006(n), where A000217(n) = n*(n+1)/2 and
 *            A153006 is the coefficient of x^n in x*(1+x)/(1-x) * Prod_{k>=1}
 *            (1 + x^(2^k-1) + 2*x^(2^k))
 * Range:     u8 n <= 42, u16 n <= 66, u32 n <= 66, u64 n <= 66, u128 n <= 66,
 *            big any n
 * Validated: partial, pass, 67 terms through n = 66 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t A000217_a(idx_t n)
{
    seq_t m = (seq_t)n;
    if (n % 2 == 0)
        return (m / 2) * (m + 1);
    return m * ((m + 1) / 2);
}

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

seq_t a(idx_t n)
{
    return A000217_a(n) - A153006_a(n);
}
