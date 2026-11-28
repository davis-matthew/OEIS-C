/*
 * A328837  Numbers k for which A328403(k) = A276086(A276086(A276086(k))) is
 *          squarefree.
 * https://oeis.org/A328837
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, hard, more
 * Formula:   search over k >= 0. k is a term when every primorial-base digit
 *            of A276087(k) = A276086(A276086(k)) is at most 1. This holds
 *            exactly when A328403(k) = A276086(A276087(k)) is squarefree.
 *            Uses a small internal bignum
 * Range:     u8 n <= 5, u16 n <= 6, u32 n <= 6, u64 n <= 6, u128 n <= 6,
 *            big any n
 * Validated: partial, pass, 6 terms through n = 6 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stddef.h>

typedef struct { uint32_t *d; size_t n, cap; } A328837_bn;

static void A328837_bn_reserve(A328837_bn *b, size_t c)
{
    if (b->cap >= c) return;
    size_t nc = b->cap ? b->cap : 16;
    while (nc < c) nc *= 2;
    uint32_t *t = (uint32_t *)realloc(b->d, nc * sizeof(uint32_t));
    if (!t) abort();
    b->d = t; b->cap = nc;
}

static void A328837_bn_set_u64(A328837_bn *b, uint64_t v)
{
    A328837_bn_reserve(b, 2);
    b->n = 0;
    while (v) { b->d[b->n++] = (uint32_t)v; v >>= 32; }
}

static void A328837_bn_mul_small(A328837_bn *b, uint32_t m)
{
    uint64_t carry = 0;
    for (size_t i = 0; i < b->n; ++i) {
        uint64_t t = (uint64_t)b->d[i] * m + carry;
        b->d[i] = (uint32_t)t;
        carry = t >> 32;
    }
    if (carry) {
        A328837_bn_reserve(b, b->n + 1);
        b->d[b->n++] = (uint32_t)carry;
    }
}

static uint32_t A328837_bn_divmod_small(A328837_bn *b, uint32_t p)
{
    uint64_t r = 0;
    for (size_t i = b->n; i-- > 0;) {
        uint64_t cur = (r << 32) | b->d[i];
        b->d[i] = (uint32_t)(cur / p);
        r = cur % p;
    }
    while (b->n && b->d[b->n - 1] == 0) b->n--;
    return (uint32_t)r;
}

/* prime table */
static uint32_t *A328837_pr = NULL;
static size_t A328837_pn = 0, A328837_pcap = 0;

static uint32_t A328837_prime(size_t i)
{
    while (A328837_pn <= i) {
        uint32_t c = A328837_pn ? A328837_pr[A328837_pn - 1] + 1 : 2;
        for (;; ++c) {
            bool ok = true;
            for (size_t j = 0; j < A328837_pn; ++j) {
                uint32_t q = A328837_pr[j];
                if ((uint64_t)q * q > c) break;
                if (c % q == 0) { ok = false; break; }
            }
            if (ok) break;
        }
        if (A328837_pn == A328837_pcap) {
            A328837_pcap = A328837_pcap ? A328837_pcap * 2 : 64;
            uint32_t *t = (uint32_t *)realloc(A328837_pr, A328837_pcap * sizeof(uint32_t));
            if (!t) abort();
            A328837_pr = t;
        }
        A328837_pr[A328837_pn++] = c;
    }
    return A328837_pr[i];
}

static A328837_bn A328837_x = {NULL, 0, 0};
static A328837_bn A328837_y = {NULL, 0, 0};

static bool A328837_test(uint64_t k)
{
    /* x = A276086(k) */
    A328837_bn_set_u64(&A328837_x, 1);
    size_t i = 0;
    while (k) {
        uint32_t p = A328837_prime(i++);
        uint32_t dgt = (uint32_t)(k % p);
        k /= p;
        while (dgt--) A328837_bn_mul_small(&A328837_x, p);
    }
    /* y = A276086(x) */
    A328837_bn_set_u64(&A328837_y, 1);
    i = 0;
    while (A328837_x.n) {
        uint32_t p = A328837_prime(i++);
        uint32_t dgt = A328837_bn_divmod_small(&A328837_x, p);
        while (dgt--) A328837_bn_mul_small(&A328837_y, p);
    }
    /* all primorial-base digits of y must be <= 1 */
    i = 0;
    while (A328837_y.n) {
        uint32_t p = A328837_prime(i++);
        if (A328837_bn_divmod_small(&A328837_y, p) > 1) return false;
    }
    return true;
}

static uint64_t *A328837_terms = NULL;
static size_t A328837_tn = 0, A328837_tcap = 0;
static uint64_t A328837_next = 0;

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    while (A328837_tn < (size_t)n) {
        uint64_t k = A328837_next++;
        if (A328837_test(k)) {
            if (A328837_tn == A328837_tcap) {
                A328837_tcap = A328837_tcap ? A328837_tcap * 2 : 16;
                uint64_t *t = (uint64_t *)realloc(A328837_terms, A328837_tcap * sizeof(uint64_t));
                if (!t) abort();
                A328837_terms = t;
            }
            A328837_terms[A328837_tn++] = k;
        }
    }
    return (seq_t)A328837_terms[n - 1];
}
