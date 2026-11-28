/*
 * A400171  Numbers k not divisible by any p^p and for which A003415(k) is a
 *          multiple of A276085(k), where A003415 is the arithmetic derivative
 *          and A276085 is the primorial base log-function.
 * https://oeis.org/A400171
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   search. Enumerate every k <= L with no p^p dividing it, building
 *            A003415(k) and A276085(k) incrementally: (k*p)' = k'*p + k, and
 *            A276085(k*p) = A276085(k) + p#/p. Keep the k for which
 *            A003415(k) = e*A276085(k) for some e >= 1 (k = 1 is included).
 *            Then sort the list, and if it holds fewer than n t...
 * Range:     u8 n <= 5, u16 n <= 10, u32 n <= 22, u64 n <= 24, u128 n <= 24,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 24 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>

static uint64_t *A400171_terms = NULL;
static size_t A400171_cnt = 0;
static size_t A400171_cap = 0;

static uint64_t A400171_pr[64];
static uint64_t A400171_pb[64];   /* product of primes < pr[j] */
static size_t A400171_np = 0;
static uint64_t A400171_L = 0;

static void A400171_push(uint64_t k)
{
    if (A400171_cnt == A400171_cap) {
        A400171_cap = A400171_cap ? A400171_cap * 2 : 1024;
        A400171_terms = (uint64_t *)realloc(A400171_terms, A400171_cap * sizeof(uint64_t));
        if (!A400171_terms) abort();
    }
    A400171_terms[A400171_cnt++] = k;
}

static void A400171_rec(size_t start, uint64_t k, uint64_t d, uint64_t av)
{
    uint64_t L = A400171_L;
    if (k == 1) {
        A400171_push(1);
    } else if (av > 0 && d >= av && d % av == 0) {
        A400171_push(k);
    }
    for (size_t j = start; j < A400171_np; ++j) {
        uint64_t p = A400171_pr[j];
        if (k > L / p) break;
        uint64_t m = k, dd = d, aa = av;
        for (uint64_t e = 1; e < p; ++e) {
            if (m > L / p) break;
            dd = dd * p + m;
            m *= p;
            aa += A400171_pb[j];
            if (aa > 13 * L + 13) break;   /* A276085 can never be reached by k' */
            A400171_rec(j + 1, m, dd, aa);
        }
    }
}

static int A400171_cmp(const void *x, const void *y)
{
    uint64_t a = *(const uint64_t *)x, b = *(const uint64_t *)y;
    return (a > b) - (a < b);
}

static void A400171_build(uint64_t L)
{
    A400171_L = L;
    A400171_cnt = 0;
    A400171_np = 0;
    uint64_t prod = 1;
    uint64_t bound = 64 * L;
    for (uint64_t c = 2; A400171_np < 64; ++c) {
        bool isp = true;
        for (uint64_t q = 2; q * q <= c; ++q)
            if (c % q == 0) { isp = false; break; }
        if (!isp) continue;
        if (prod > bound) break;
        A400171_pr[A400171_np] = c;
        A400171_pb[A400171_np] = prod;
        A400171_np++;
        prod *= c;
    }
    A400171_rec(0, 1, 0, 0);
    qsort(A400171_terms, A400171_cnt, sizeof(uint64_t), A400171_cmp);
}

seq_t a(idx_t n)
{
    if (n == 0) n = 1;
    if (A400171_L == 0 || A400171_cnt < (size_t)n) {
        uint64_t L = A400171_L ? A400171_L : 1024;
        if (A400171_L != 0 || A400171_cnt < (size_t)n) {
            for (;;) {
                A400171_build(L);
                if (A400171_cnt >= (size_t)n) break;
                if (L > (uint64_t)1000000000000000ULL) break;
                L *= 4;
            }
        }
    }
    if (A400171_cnt < (size_t)n) return (seq_t)0;
    return (seq_t)A400171_terms[n - 1];
}
