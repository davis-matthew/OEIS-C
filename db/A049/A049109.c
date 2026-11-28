/*
 * A049109  Number of divisors of A005238(n).
 * https://oeis.org/A049109
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = tau(A005238(n)), where A005238 = numbers k with
 *            tau(k)=tau(k+1)=tau(k+2); computed by sieve search then
 *            trial-division divisor count
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t *A005238_terms = NULL;
static idx_t A005238_nterms = 0, A005238_tcap = 0;
static uint64_t A005238_lim = 0;

static void A005238_push_term(uint64_t k) {
    if (A005238_nterms == A005238_tcap) {
        idx_t nc = A005238_tcap ? A005238_tcap * 2 : 1024;
        A005238_terms = (uint64_t *)realloc(A005238_terms, (size_t)nc * sizeof(uint64_t));
        A005238_tcap = nc;
    }
    A005238_terms[A005238_nterms++] = k;
}

static void A005238_extend(uint64_t newlim) {
    uint64_t M = newlim + 2, d, m, k;
    uint16_t *tau = (uint16_t *)calloc((size_t)(M + 1), sizeof(uint16_t));
    for (d = 1; d <= M; d++)
        for (m = d; m <= M; m += d)
            tau[m]++;
    for (k = A005238_lim + 1; k <= newlim; k++)
        if (tau[k] == tau[k + 1] && tau[k + 1] == tau[k + 2])
            A005238_push_term(k);
    free(tau);
    A005238_lim = newlim;
}

static uint64_t A005238_a(idx_t n) {
    while (A005238_nterms < n)
        A005238_extend(A005238_lim ? A005238_lim * 2 : 65536);
    return A005238_terms[n - 1];
}

static uint64_t tau_u64(uint64_t k) {
    uint64_t res = 1, p;
    for (p = 2; p * p <= k; p++) {
        if (k % p == 0) {
            uint64_t e = 0;
            while (k % p == 0) { k /= p; e++; }
            res *= (e + 1);
        }
    }
    if (k > 1) res *= 2;
    return res;
}

seq_t a(idx_t n) {
    return (seq_t)tau_u64(A005238_a(n));
}
