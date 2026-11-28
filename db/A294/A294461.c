/*
 * A294461  E.g.f.: exp(-Sum_{n>=1} A050999(n) * x^n).
 * https://oeis.org/A294461
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(0) = 1, a(n) = -Sum_{k=1..n}
 *            k*A050999(k)*((n-1)!/(n-k)!)*a(n-k) for n > 0 (integer form of
 *            the e.g.f. recurrence)
 * Range:     i8 n <= 3, i16 n <= 5, i32 n <= 9, i64 n <= 16, i128 n <= 28,
 *            big any n
 * Validated: full, pass, 425 terms through n = 424 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t A050999_sigma_k(idx_t m, uint8_t k)
{
    seq_t res = (seq_t)1;
    idx_t n = m;
    for (idx_t p = 2; p * p <= n; ++p) {
        if (n % p == 0) {
            idx_t ex = 0;
            while (n % p == 0) { n /= p; ++ex; }
            seq_t pk = (seq_t)1;
            for (idx_t i = 0; i < k; ++i) pk *= (seq_t)p;
            seq_t term = (seq_t)0, pw = (seq_t)1;
            for (idx_t i = 0; i <= ex; ++i) { term += pw; pw *= pk; }
            res *= term;
        }
    }
    if (n > 1) {
        seq_t pk = (seq_t)1;
        for (idx_t i = 0; i < k; ++i) pk *= (seq_t)n;
        res *= ((seq_t)1 + pk);
    }
    return res;
}

static seq_t A050999_a(idx_t n)
{
    if ((n & 1) == 1) return A050999_sigma_k(n, 2);
    return A050999_sigma_k(n, 2) - (seq_t)4 * A050999_sigma_k(n / 2, 2);
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    seq_t *c = mem_new(seq_t, n + 1);
    seq_t *r = mem_new(seq_t, n + 1);
    for (idx_t k = 1; k <= n; ++k) c[k] = A050999_a(k);
    r[0] = (seq_t)1;
    for (idx_t m = 1; m <= n; ++m) {
        seq_t sum = (seq_t)0;
        seq_t f = (seq_t)1; /* (m-1)!/(m-k)! */
        for (idx_t k = 1; k <= m; ++k) {
            if (k > 1) f *= (seq_t)(m - k + 1);
            sum += (seq_t)k * c[k] * f * r[m - k];
        }
        r[m] = -sum;
    }
    seq_t res = r[n];
    mem_free(c);
    mem_free(r);
    return res;
}
