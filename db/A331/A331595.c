/*
 * A331595  a(n) = gcd(A122111(n), A241909(n)).
 * https://oeis.org/A331595
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = gcd(A122111(n), A241909(n)), computed prime by prime as
 *            the minimum of the exponents of the k-th prime in A122111(n) and
 *            A241909(n)
 * Range:     u8 n <= 18, u16 n <= 52, u32 n <= 130, u64 n <= 310,
 *            u128 n <= 718, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   factor_u64, ipow_idx
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <stddef.h>
#include "../utils/factor_u64.h"
#include "../utils/ipow_idx.h"

static uint32_t *A331595_pr = NULL;
static size_t A331595_sz = 0;
static size_t A331595_cap = 0;
static uint32_t A331595_cand = 3;

static void A331595_add_next_prime(void)
{
    if (A331595_cap == 0) {
        A331595_cap = 64;
        A331595_pr = (uint32_t *)malloc(A331595_cap * sizeof(uint32_t));
        if (!A331595_pr) abort();
        A331595_pr[0] = 2;
        A331595_sz = 1;
        return;
    }
    for (;;) {
        uint32_t p = A331595_cand;
        bool ok = true;
        for (size_t i = 0; i < A331595_sz; ++i) {
            uint32_t q = A331595_pr[i];
            if ((uint64_t)q * q > (uint64_t)p) break;
            if (p % q == 0) { ok = false; break; }
        }
        A331595_cand += 2;
        if (!ok) continue;
        if (A331595_sz == A331595_cap) {
            A331595_cap <<= 1;
            A331595_pr = (uint32_t *)realloc(A331595_pr, A331595_cap * sizeof(uint32_t));
            if (!A331595_pr) abort();
        }
        A331595_pr[A331595_sz++] = p;
        return;
    }
}

/* k-th prime, k >= 1 */
static uint32_t A331595_get_prime(idx_t k)
{
    while (A331595_sz < (size_t)k) A331595_add_next_prime();
    return A331595_pr[(size_t)k - 1];
}

/* index of the prime p (p must be prime) */
static idx_t A331595_prime_index(uint64_t p)
{
    while (A331595_sz == 0 || (uint64_t)A331595_pr[A331595_sz - 1] < p)
        A331595_add_next_prime();
    size_t lo = 0, hi = A331595_sz - 1;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if ((uint64_t)A331595_pr[mid] < p) lo = mid + 1;
        else hi = mid;
    }
    return (idx_t)(lo + 1);
}

static int A331595_cmp_idx(const void *x, const void *y)
{
    idx_t va = *(const idx_t *)x;
    idx_t vb = *(const idx_t *)y;
    return (va > vb) - (va < vb);
}

#define A331595_MAXK 80

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)1;

    uint64_t pr[64], ex[64];
    size_t cnt = 0;
    factor_u64((uint64_t)n, pr, ex, &cnt);

    idx_t ind[A331595_MAXK];
    size_t total = 0;
    for (size_t i = 0; i < cnt; ++i) {
        idx_t pi = A331595_prime_index(pr[i]);
        for (uint64_t e = 0; e < ex[i]; ++e) ind[total++] = pi;
    }
    if (total == 0) return (seq_t)1;
    qsort(ind, total, sizeof(idx_t), A331595_cmp_idx);

    idx_t e1[A331595_MAXK + 1], e2[A331595_MAXK + 1];
    for (size_t k = 0; k <= A331595_MAXK; ++k) { e1[k] = 0; e2[k] = 0; }

    /* A122111: conjugate partition */
    {
        idx_t remaining = (idx_t)total;
        idx_t last_part = 1;
        size_t pos = 0;
        while (pos < total) {
            idx_t cur = ind[pos];
            size_t freq = 0;
            while (pos < total && ind[pos] == cur) { ++freq; ++pos; }
            e1[remaining] += cur - last_part + 1;
            remaining -= (idx_t)freq;
            last_part = cur + 1;
        }
    }

    /* A241909 */
    if (total == 1) {
        e2[1] = ind[0];
    } else {
        for (size_t j = 0; j < total; ++j) {
            idx_t ex2;
            if (j == 0) ex2 = ind[0] - 1;
            else if (j == total - 1) ex2 = 1 + ind[j] - ind[j - 1];
            else ex2 = ind[j] - ind[j - 1];
            e2[j + 1] += ex2;
        }
    }

    seq_t result = (seq_t)1;
    for (size_t k = 1; k <= total; ++k) {
        idx_t m = e1[k] < e2[k] ? e1[k] : e2[k];
        if (m > 0)
            result = result * ipow_idx((seq_t)A331595_get_prime((idx_t)k), m);
    }
    return result;
}
