/*
 * A165496  Values k: A165495(k) is odd.
 * https://oeis.org/A165496
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   search: k is a term iff A165495(k) is odd, where A165495(k) is
 *            the * first value not divisible by 4 when iterating x -> x +
 *            tau(x) from * 2*(2k-1)^2 (at least one step). tau is computed
 *            with a segmented divisor-count sieve
 * Range:     u8 n <= 21, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   isqrt_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/isqrt_u64.h"

static uint32_t *A165496_pr = NULL;
static size_t A165496_npr = 0;
static uint64_t A165496_prlim = 0;

static void A165496_ensure_primes(uint64_t lim)
{
    uint64_t nl, i, j;
    char *s;
    size_t c = 0;
    if (lim <= A165496_prlim) return;
    nl = A165496_prlim * 2;
    if (nl < lim) nl = lim;
    if (nl < 1024) nl = 1024;
    s = (char *)calloc((size_t)nl + 1, 1);
    for (i = 2; i * i <= nl; i++)
        if (!s[i])
            for (j = i * i; j <= nl; j += i) s[j] = 1;
    for (i = 2; i <= nl; i++) if (!s[i]) c++;
    free(A165496_pr);
    A165496_pr = (uint32_t *)malloc(c * sizeof(uint32_t));
    c = 0;
    for (i = 2; i <= nl; i++) if (!s[i]) A165496_pr[c++] = (uint32_t)i;
    free(s);
    A165496_npr = c;
    A165496_prlim = nl;
}

#define A165496_BMAX ((uint64_t)1 << 18)
static uint64_t *A165496_rem = NULL;
static uint32_t *A165496_tau = NULL;

/* A165495-style run from k0: returns first x (after >= 1 step) with x % 4 != 0 */
static uint64_t A165496_run(uint64_t k0)
{
    uint64_t k = k0, B = 4096;
    if (!A165496_rem) {
        A165496_rem = (uint64_t *)malloc((size_t)A165496_BMAX * sizeof(uint64_t));
        A165496_tau = (uint32_t *)malloc((size_t)A165496_BMAX * sizeof(uint32_t));
    }
    for (;;) {
        uint64_t L = k, H = L + B, i;
        size_t t;
        A165496_ensure_primes(isqrt_u64(H - 1) + 1);
        for (i = 0; i < B; i++) {
            A165496_rem[i] = L + i;
            A165496_tau[i] = 1;
        }
        for (t = 0; t < A165496_npr; t++) {
            uint64_t p = A165496_pr[t], j;
            if (p * p > H - 1) break;
            j = ((L + p - 1) / p) * p;
            for (; j < H; j += p) {
                uint64_t idx = j - L;
                uint64_t r = A165496_rem[idx] / p;
                uint32_t e = 1;
                while (r % p == 0) { r /= p; e++; }
                A165496_rem[idx] = r;
                A165496_tau[idx] *= (e + 1);
            }
        }
        for (i = 0; i < B; i++)
            if (A165496_rem[i] > 1) A165496_tau[i] *= 2;
        while (k < H) {
            k += A165496_tau[k - L];
            if (k % 4 != 0) return k;
        }
        if (B < A165496_BMAX) B *= 2;
    }
}

static uint64_t *A165496_found = NULL;
static size_t A165496_cnt = 0, A165496_cap = 0;
static uint64_t A165496_next = 1;

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    while (A165496_cnt < (size_t)n) {
        uint64_t k = A165496_next++;
        uint64_t m = 2 * k - 1;
        if (A165496_run(2 * m * m) & 1) {
            if (A165496_cnt == A165496_cap) {
                A165496_cap = A165496_cap ? A165496_cap * 2 : 64;
                A165496_found = (uint64_t *)realloc(A165496_found,
                                    A165496_cap * sizeof(uint64_t));
            }
            A165496_found[A165496_cnt++] = k;
        }
    }
    return (seq_t)A165496_found[n - 1];
}
