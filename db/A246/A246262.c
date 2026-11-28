/*
 * A246262  Inverse function to injection A246261, partial sums of A246260.
 * https://oeis.org/A246262
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 0, a(n) = a(n-1) + A246260(n), where A246260(k) = 1 iff
 *            A003961(k) == 1 (mod 4); computed by a sieve with cached prefix
 *            sums
 * Range:     u8 n <= 502, u16 n <= 10001, u32 n <= 10001, u64 n <= 10001,
 *            u128 n <= 10001, big any n
 * Validated: full, pass, 10002 terms through n = 10001 (2026-11-26)
 * Helpers:   next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/next_prime.h"

static uint32_t *A246262_pref = NULL;
static size_t A246262_cap = 0;

static void A246262_build(size_t N) {
    uint32_t *spf = (uint32_t *)calloc(N + 1, sizeof(uint32_t));
    unsigned char *par = (unsigned char *)calloc(N + 1, 1);
    uint32_t *pref = (uint32_t *)malloc((N + 1) * sizeof(uint32_t));
    if (!spf || !par || !pref) { free(spf); free(par); free(pref); return; }
    for (size_t i = 2; i <= N; i++) {
        if (spf[i] == 0) {
            for (size_t j = i; j <= N; j += i)
                if (spf[j] == 0) spf[j] = (uint32_t)i;
        }
    }
    pref[0] = 0;
    if (N >= 1) { par[1] = 0; pref[1] = 1; }
    for (size_t k = 2; k <= N; k++) {
        uint32_t p = spf[k];
        unsigned char g = 0;
        if (p == k) g = ((next_prime(p) & 3) == 3) ? 1 : 0;
        else g = (unsigned char)(par[k / p] ^ par[p]);
        if (p == k) par[k] = g; else par[k] = g;
        pref[k] = pref[k - 1] + (par[k] ? 0 : 1);
    }
    free(spf); free(par);
    free(A246262_pref);
    A246262_pref = pref;
    A246262_cap = N + 1;
}

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)0;
    if ((size_t)n >= A246262_cap) {
        size_t N = (size_t)n * 2;
        if (N < 1024) N = 1024;
        A246262_build(N);
        if ((size_t)n >= A246262_cap) return (seq_t)0;
    }
    return (seq_t)A246262_pref[(size_t)n];
}
