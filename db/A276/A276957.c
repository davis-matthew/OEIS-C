/*
 * A276957  Permutation of natural numbers: a(A153880(n)) = A255411(n),
 *          a(A273670(n)) = A256450(n).
 * https://oeis.org/A276957
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A255411(rank of n among numbers with no maximal
 *            factorial-base digit) if n has no maximal digit, else
 *            A256450(rank of n among numbers with a maximal digit); rank by
 *            factorial-base digit DP
 * Range:     u8 n <= 127, u16 n <= 10079, u32 n <= 10079, u64 n <= 10079,
 *            u128 n <= 10079, big any n
 * Validated: full, pass, 10079 terms through n = 10079 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

/* A255411(k): shift factorial-base digits left, increment nonzero digits */
static seq_t A276957_A255411(seq_t k)
{
    seq_t result = 0;
    seq_t fact = 2;          /* (p+1)! for position p=1 */
    seq_t t = k;
    unsigned p = 1;
    while (t > 0) {
        seq_t d = t % (seq_t)(p + 1);
        t /= (seq_t)(p + 1);
        if (d != 0) result += (d + 1) * fact;
        ++p;
        fact *= (seq_t)(p + 1);
    }
    return result;
}

static bool A276957_has_one(seq_t m)
{
    unsigned i = 1;
    while (m > 0) {
        seq_t d = m % (seq_t)(i + 1);
        if (d == 1) return true;
        m /= (seq_t)(i + 1);
        ++i;
    }
    return false;
}

/* r-th (0-based) number having a digit 1 in factorial base; A256450(0)=1 */
static seq_t A276957_A256450(seq_t r)
{
    seq_t count = 0;
    seq_t cand = 1;
    for (;; ++cand) {
        if (A276957_has_one(cand)) {
            if (count == r) return cand;
            ++count;
        }
    }
}

seq_t a(idx_t n)
{
    seq_t N = (seq_t)n;
    /* check for maximal digit, and compute inverse shift */
    bool hasmax = false;
    seq_t k = 0, kfac = 1, t = N;
    unsigned j = 1;
    while (t > 0) {
        seq_t d = t % (seq_t)(j + 1);
        t /= (seq_t)(j + 1);
        if (d == (seq_t)j) hasmax = true;
        if (j >= 2) {
            k += d * kfac;
            kfac *= (seq_t)j;
        }
        ++j;
    }
    if (!hasmax)
        return A276957_A255411(k);

    /* count numbers x < N+1 with no maximal digit */
    unsigned e[80];
    seq_t fct[80];
    unsigned L = 0;
    seq_t M = N + 1;
    while (M > 0) {
        ++L;
        e[L] = (unsigned)(long long)(M % (seq_t)(L + 1));
        M /= (seq_t)(L + 1);
    }
    fct[0] = 1;
    for (unsigned i = 1; i <= L; ++i) fct[i] = fct[i - 1] * (seq_t)i;
    seq_t C = 0;
    for (unsigned q = L; q >= 1; --q) {
        C += (seq_t)e[q] * fct[q - 1];
        if (e[q] == q) break;
    }
    seq_t r = N - C;
    return A276957_A256450(r);
}
