/*
 * A336560  Numbers k at which points A336456(k) appears multiplicative, but
 *          A051027(k) does not.
 * https://oeis.org/A336560
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k (k>=1) with A336456(k) = Product_{p^e||k}
 *            A336456(p^e) but A051027(k) != Product_{p^e||k} A051027(p^e);
 *            found by a cached linear search over k, where A051027 =
 *            sigma(sigma(k)) and A336456 = A335915(sigma(sigma(k)))
 * Range:     u8 n <= 19, u16 n <= 5937, u32 n <= 25000, u64 n <= 25000,
 *            u128 n <= 25000, big any n
 * Validated: full, pass, 25000 terms through n = 25000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static int A336560_factor(uint64_t m, uint64_t *pr, int *ex)
{
    int c = 0;
    for (uint64_t p = 2; p * p <= m; ++p) {
        if (m % p == 0) {
            int e = 0;
            while (m % p == 0) { m /= p; ++e; }
            pr[c] = p; ex[c] = e; ++c;
        }
    }
    if (m > 1) { pr[c] = m; ex[c] = 1; ++c; }
    return c;
}

static uint64_t A336560_sigma(uint64_t m)
{
    uint64_t pr[64];
    int ex[64];
    int c = A336560_factor(m, pr, ex);
    uint64_t r = 1;
    for (int i = 0; i < c; ++i) {
        uint64_t term = 1, pw = 1;
        for (int j = 0; j < ex[i]; ++j) { pw *= pr[i]; term += pw; }
        r *= term;
    }
    return r;
}

static uint64_t A336560_odd(uint64_t x)
{
    while (x && (x & 1) == 0) x >>= 1;
    return x;
}

/* A335915 */
static uint64_t A336560_g(uint64_t m)
{
    uint64_t pr[64];
    int ex[64];
    int c = A336560_factor(m, pr, ex);
    uint64_t r = 1;
    for (int i = 0; i < c; ++i) {
        if (pr[i] == 2) continue;
        uint64_t f = A336560_odd(pr[i] - 1) * A336560_odd(pr[i] + 1);
        for (int j = 0; j < ex[i]; ++j) r *= f;
    }
    return r;
}

static bool A336560_test(uint64_t k)
{
    uint64_t pr[64];
    int ex[64];
    int c = A336560_factor(k, pr, ex);
    if (c < 2) return false;
    uint64_t prodS = 1, prodB = 1;
    for (int i = 0; i < c; ++i) {
        uint64_t q = 1;
        for (int j = 0; j < ex[i]; ++j) q *= pr[i];
        uint64_t s = A336560_sigma(A336560_sigma(q));
        prodS *= s;
        prodB *= A336560_g(s);
    }
    uint64_t S = A336560_sigma(A336560_sigma(k));
    uint64_t B = A336560_g(S);
    return B == prodB && S != prodS;
}

static uint64_t *A336560_terms = 0;
static size_t A336560_cnt = 0, A336560_cap = 0;
static uint64_t A336560_next = 2;

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    while (A336560_cnt < (size_t)n) {
        if (A336560_test(A336560_next)) {
            if (A336560_cnt == A336560_cap) {
                A336560_cap = A336560_cap ? A336560_cap * 2 : 1024;
                A336560_terms = (uint64_t *)realloc(A336560_terms, A336560_cap * sizeof(uint64_t));
            }
            A336560_terms[A336560_cnt++] = A336560_next;
        }
        ++A336560_next;
    }
    return (seq_t)A336560_terms[n - 1];
}
