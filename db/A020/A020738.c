/*
 * A020738  Consider number of divisors of binomial(n, k), k=0..n; a(n) =
 *          multiplicity of the maximum value.
 * https://oeis.org/A020738
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of k in 0..n where d(binomial(n,k)) is largest; d
 *            is kept exactly as prod q^v_q (each e+1 is at most 64) and updated
 *            from k to k+1
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-22)
 * Helpers:   build_spf
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

/* a(n) = multiplicity of the largest d(binomial(n,k)), k = 0..n. With
   binomial(n,k) = prod p^e_p, d = prod (e_p + 1), and every e_p + 1 <=
   log2(n) + 1 is 15 or less for n < 2^14 (at most 64 for 64-bit n), so d is
   exactly prod over q <= 61 of q^v_q. The vector v is kept up to date as the
   exponents change from k to k+1 (only the primes of n-k and k+1 move), so
   ties are exact and each step is cheap. (The old code compared sums of
   logs with a tolerance, missing ties, and recomputed the sum over all
   primes for every k, which timed out.) */
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <math.h>
#include "../utils/build_spf.h"

#define A020738_NQ 18
static const unsigned A020738_q[A020738_NQ] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53, 59, 61};

/* v += sign * exponents of m (m <= 65) */
static void A020738_addfac(int64_t *v, unsigned m, int sign)
{
    int j;
    for (j = 0; j < A020738_NQ && m > 1; j++)
        while (m % A020738_q[j] == 0) { m /= A020738_q[j]; v[j] += sign; }
}

seq_t a(idx_t n)
{
    idx_t *spf = NULL, k;
    uint32_t *ex;
    int64_t v[A020738_NQ] = {0}, best[A020738_NQ] = {0};
    long double logq[A020738_NQ], bestlog = -1.0L;
    uint64_t cnt = 0;
    int j;
    if (n < 1) return (seq_t)0;
    build_spf(n, &spf);
    ex = (uint32_t *)calloc((size_t)n + 1, sizeof(uint32_t));   /* indexed by prime */
    if (!ex) exit(EXIT_FAILURE);
    for (j = 0; j < A020738_NQ; j++) logq[j] = logl((long double)A020738_q[j]);
    for (k = 0;; ++k) {
        /* d(binomial(n,k)) = prod q^v_q */
        int same = 1;
        long double lg = 0.0L;
        for (j = 0; j < A020738_NQ; j++) { lg += (long double)v[j] * logq[j]; if (v[j] != best[j]) same = 0; }
        if (cnt > 0 && same) cnt++;
        else if (lg > bestlog) { bestlog = lg; cnt = 1; for (j = 0; j < A020738_NQ; j++) best[j] = v[j]; }
        if (k == n) break;
        {   /* binomial(n,k+1) = binomial(n,k) * (n-k)/(k+1) */
            idx_t num = n - k, den = k + 1, x;
            for (x = num; x > 1; ) {
                idx_t q = spf[x];
                while (x % q == 0) {
                    x /= q;
                    A020738_addfac(v, ex[q] + 1, -1);
                    ex[q]++;
                    A020738_addfac(v, ex[q] + 1, +1);
                }
            }
            for (x = den; x > 1; ) {
                idx_t q = spf[x];
                while (x % q == 0) {
                    x /= q;
                    A020738_addfac(v, ex[q] + 1, -1);
                    ex[q]--;
                    A020738_addfac(v, ex[q] + 1, +1);
                }
            }
        }
    }
    free(ex);
    free(spf);
    return (seq_t)cnt;
}
