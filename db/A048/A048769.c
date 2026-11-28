/*
 * A048769  Numbers n such that A048767(n+1)=A048767(n).
 * https://oeis.org/A048769
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   search: n is a term when A048767(n+1) = A048767(n), where
 *            A048767(m) = Product_{p^e || m} prime(e)^pi(p). The products are
 *            not computed, because they overflow. By unique factorization,
 *            two of them are equal exactly when, for every exponent e, the
 *            sum of pi(p) over the primes p with p^e || m is th...
 * Range:     u8 n <= 4, u16 n <= 39, u32 n <= 41, u64 n <= 41, u128 n <= 41,
 *            big any n
 * Validated: partial, pass, 41 terms through n = 41 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

static uint32_t *A048769_spf = NULL;   /* smallest prime factor */
static uint32_t *A048769_pi = NULL;    /* prime counting function */
static uint64_t A048769_lim = 0;

static void A048769_build(uint64_t lim)
{
    uint64_t i, j;
    uint32_t cnt = 0;
    free(A048769_spf);
    free(A048769_pi);
    A048769_spf = (uint32_t *)calloc((size_t)lim + 1, sizeof(uint32_t));
    A048769_pi = (uint32_t *)calloc((size_t)lim + 1, sizeof(uint32_t));
    if (!A048769_spf || !A048769_pi) abort();
    for (i = 2; i <= lim; ++i) {
        if (A048769_spf[i] == 0) {
            A048769_spf[i] = (uint32_t)i;
            if (i * i <= lim)
                for (j = i * i; j <= lim; j += i)
                    if (A048769_spf[j] == 0) A048769_spf[j] = (uint32_t)i;
        }
    }
    for (i = 0; i <= lim; ++i) {
        if (i >= 2 && A048769_spf[i] == i) cnt++;
        A048769_pi[i] = cnt;
    }
    A048769_lim = lim;
}

/* sig[e] = sum of pi(p) over primes p exactly dividing m to power e */
static void A048769_sig(uint64_t m, uint64_t sig[64])
{
    memset(sig, 0, 64 * sizeof(uint64_t));
    while (m > 1) {
        uint32_t p = A048769_spf[m];
        unsigned e = 0;
        while (m % p == 0) { m /= p; e++; }
        sig[e] += A048769_pi[p];
    }
}

seq_t a(idx_t n)
{
    static idx_t *terms = NULL;
    static size_t cnt = 0, cap = 0;
    static uint64_t next_m = 1;
    static uint64_t prev[64], cur[64];
    static bool inited = false;

    if (!inited) {
        A048769_build(1 << 16);
        A048769_sig(1, prev);
        inited = true;
    }
    while (cnt < (size_t)n) {
        if (next_m + 1 > A048769_lim)
            A048769_build(A048769_lim * 2);
        A048769_sig(next_m + 1, cur);
        if (memcmp(cur, prev, sizeof(cur)) == 0) {
            if (cnt == cap) {
                cap = cap ? cap * 2 : 64;
                terms = (idx_t *)realloc(terms, cap * sizeof(idx_t));
                if (!terms) abort();
            }
            terms[cnt++] = (idx_t)next_m;
        }
        memcpy(prev, cur, sizeof(cur));
        next_m++;
    }
    return (seq_t)terms[(size_t)n - 1];
}
