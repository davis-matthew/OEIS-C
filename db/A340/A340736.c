/*
 * A340736  Prime values in A067439, in the order in which they appear.
 * https://oeis.org/A340736
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A067439(A340731(n)); A067439(k) = Sum_{e|k}
 *            mu(e)*e*T(k/e), T(m) = m^2 - Sum_{j=1..m} sigma(j); sieve over k
 *            with a doubling limit, keeping the prime values in order
 * Range:     u8 n <= 11, u16 n <= 66, u32 n <= 7940, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"

static uint64_t *A340736_terms = 0;
static idx_t A340736_cnt = 0;
static idx_t A340736_limit = 0;

static void A340736_build(idx_t L)
{
    uint64_t *P = (uint64_t *)calloc((size_t)L + 1, sizeof(uint64_t));
    int64_t *S = (int64_t *)calloc((size_t)L + 1, sizeof(int64_t));
    int8_t *mu = (int8_t *)malloc((size_t)L + 1);
    bool *comp = (bool *)calloc((size_t)L + 1, sizeof(bool));
    idx_t i, d, m;
    for (i = 0; i <= L; i++) mu[i] = 1;
    for (i = 2; i <= L; i++) {
        if (!comp[i]) {
            for (m = i; m <= L; m += i) {
                if (m > i) comp[m] = true;
                mu[m] = (int8_t)-mu[m];
            }
            if (i <= L / i) {
                idx_t sq = i * i;
                for (m = sq; m <= L; m += sq) mu[m] = 0;
            }
        }
    }
    free(comp);
    for (d = 1; d <= L; d++)
        for (m = d; m <= L; m += d) P[m] += d;
    for (i = 1; i <= L; i++) P[i] += P[i - 1];
    for (d = 1; d <= L; d++) {
        if (mu[d] == 0) continue;
        for (m = d, i = 1; m <= L; m += d, i++) {
            int64_t t = (int64_t)(i * i - P[i]);
            if (mu[d] > 0) S[m] += (int64_t)d * t;
            else S[m] -= (int64_t)d * t;
        }
    }
    free(A340736_terms);
    A340736_terms = (uint64_t *)malloc(sizeof(uint64_t) * ((size_t)L + 1));
    A340736_cnt = 0;
    for (i = 2; i <= L; i++) {
        if (S[i] > 1 && is_prime_u64((uint64_t)S[i]))
            A340736_terms[A340736_cnt++] = (uint64_t)S[i];
    }
    A340736_limit = L;
    free(P); free(S); free(mu);
}

seq_t a(idx_t n)
{
    if (A340736_limit == 0) A340736_build(2048);
    while (A340736_cnt < n) A340736_build(A340736_limit * 2);
    return (seq_t)A340736_terms[n - 1];
}
