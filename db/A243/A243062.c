/*
 * A243062  Permutation of natural numbers, a composition of A048673 and
 *          A241909: a(n) = A241909(A048673(n)).
 * https://oeis.org/A243062
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A241909(A048673(n)), where A048673(n) = (A003961(n)+1)/2
 *            and A241909(p_i1*...*p_ik) (i1<=...<=ik) = 2^(i1-1) * 3^(i2-i1)
 *            * ... * p_k^(1+ik-i_{k-1}), with A241909(p_i) = 2^i and
 *            A241909(1) = 1
 * Range:     u8 n <= 11, u16 n <= 23, u32 n <= 53, u64 n <= 80, u128 n <= 127,
 *            big any n
 * Validated: full, pass, 242 terms through n = 242 (2026-11-26)
 * Helpers:   factor_u64, ipow_idx, next_prime, nth_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/factor_u64.h"
#include "../utils/ipow_idx.h"
#include "../utils/nth_prime.h"
#include "../utils/next_prime.h"

/* pi(x) for x up to a cached sieve limit (grown on demand) */
static uint32_t *A243062_pi_tab = NULL;
static uint64_t A243062_pi_lim = 0;

static void A243062_build_pi(uint64_t lim)
{
    uint64_t L = A243062_pi_lim ? A243062_pi_lim : 1024;
    while (L < lim) L *= 2;
    unsigned char *comp = (unsigned char *)malloc((size_t)(L + 1));
    if (!comp) abort();
    memset(comp, 0, (size_t)(L + 1));
    comp[0] = 1;
    comp[1] = 1;
    for (uint64_t i = 2; i * i <= L; ++i)
        if (!comp[i])
            for (uint64_t j = i * i; j <= L; j += i) comp[j] = 1;
    uint32_t *tab = (uint32_t *)realloc(A243062_pi_tab, (size_t)(L + 1) * sizeof(uint32_t));
    if (!tab) abort();
    uint32_t c = 0;
    for (uint64_t i = 0; i <= L; ++i) {
        if (!comp[i]) ++c;
        tab[i] = c;
    }
    free(comp);
    A243062_pi_tab = tab;
    A243062_pi_lim = L;
}

static idx_t A243062_prime_index(uint64_t p)
{
    if (p > A243062_pi_lim) A243062_build_pi(p);
    return (idx_t)A243062_pi_tab[p];
}

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)1;

    uint64_t pr[64], ex[64];
    size_t cnt = 0;

    /* A048673(n) = (A003961(n)+1)/2 */
    factor_u64((uint64_t)n, pr, ex, &cnt);
    uint64_t prod = 1;
    for (size_t i = 0; i < cnt; ++i) {
        uint64_t np = next_prime(pr[i]);
        for (uint64_t k = 0; k < ex[i]; ++k) prod *= np;
    }
    uint64_t m = (prod + 1) / 2;
    if (m <= 1) return (seq_t)1;

    /* A241909(m) */
    factor_u64(m, pr, ex, &cnt);
    if (cnt == 1 && ex[0] == 1) {
        return ipow_idx((seq_t)2, A243062_prime_index(pr[0]));
    }

    idx_t ind[130];
    size_t total = 0;
    for (size_t i = 0; i < cnt; ++i) {
        idx_t pi = A243062_prime_index(pr[i]);
        for (uint64_t e = 0; e < ex[i]; ++e) ind[total++] = pi;
    }

    seq_t result = (seq_t)1;
    for (size_t j = 0; j < total; ++j) {
        uint64_t p = nth_prime((idx_t)(j + 1));
        idx_t exp;
        if (j == 0) {
            exp = ind[0] - 1;
        } else if (j == total - 1) {
            exp = 1 + ind[j] - ind[j - 1];
        } else {
            exp = ind[j] - ind[j - 1];
        }
        result = result * ipow_idx((seq_t)p, exp);
    }
    return result;
}
