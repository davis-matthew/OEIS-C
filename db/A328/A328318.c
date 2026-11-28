/*
 * A328318  Number of nonzero digits in representation of A328316(n) in
 *          primorial base; Number of distinct prime factors in A328316(1+n).
 * https://oeis.org/A328318
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base, hard, more
 * Formula:   a(n) = A267263(A328316(n)), i.e. the number of nonzero
 *            primorial-base digits of A328316(n), where A328316(0) = 0 and
 *            A328316(n) = A276086(A328316(n-1)). A328316(n) gets very large
 *            very quickly, so it is computed with a private multi-precision
 *            integer (uint32 limbs); only the small count is returned
 * Range:     u8 n <= 10, u16 n <= 11, u32 n <= 11, u64 n <= 11, u128 n <= 11,
 *            big any n
 * Validated: partial, pass, 12 terms through n = 11 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    uint32_t *d;   /* little-endian limbs */
    size_t len;    /* number of used limbs (0 means value 0) */
    size_t cap;
} A328318_big;

static uint32_t A328318_prime(size_t k)
{
    static uint32_t *pr = NULL;
    static size_t sz = 0, cap = 0;
    if (sz == 0) {
        cap = 1024;
        pr = (uint32_t *)malloc(cap * sizeof(uint32_t));
        if (!pr) abort();
        pr[0] = 2; sz = 1;
    }
    while (sz < k) {
        uint32_t c = pr[sz - 1] + (sz == 1 ? 1 : 2);
        for (;; c += 2) {
            bool ok = true;
            for (size_t i = 0; i < sz; ++i) {
                uint32_t q = pr[i];
                if ((uint64_t)q * q > c) break;
                if (c % q == 0) { ok = false; break; }
            }
            if (ok) break;
        }
        if (sz == cap) {
            cap *= 2;
            pr = (uint32_t *)realloc(pr, cap * sizeof(uint32_t));
            if (!pr) abort();
        }
        pr[sz++] = c;
    }
    return pr[k - 1];
}

static void A328318_reserve(A328318_big *b, size_t need)
{
    if (need <= b->cap) return;
    size_t nc = b->cap ? b->cap : 4;
    while (nc < need) nc *= 2;
    b->d = (uint32_t *)realloc(b->d, nc * sizeof(uint32_t));
    if (!b->d) abort();
    b->cap = nc;
}

static void A328318_set_small(A328318_big *b, uint32_t v)
{
    A328318_reserve(b, 1);
    if (v) { b->d[0] = v; b->len = 1; } else b->len = 0;
}

static void A328318_mul_small(A328318_big *b, uint32_t m)
{
    uint64_t carry = 0;
    for (size_t i = 0; i < b->len; ++i) {
        uint64_t t = (uint64_t)b->d[i] * m + carry;
        b->d[i] = (uint32_t)t;
        carry = t >> 32;
    }
    if (carry) {
        A328318_reserve(b, b->len + 1);
        b->d[b->len++] = (uint32_t)carry;
    }
}

/* b /= p, returns remainder */
static uint32_t A328318_div_small(A328318_big *b, uint32_t p)
{
    uint64_t rem = 0;
    for (size_t i = b->len; i-- > 0;) {
        uint64_t cur = (rem << 32) | b->d[i];
        b->d[i] = (uint32_t)(cur / p);
        rem = cur % p;
    }
    while (b->len > 0 && b->d[b->len - 1] == 0) b->len--;
    return (uint32_t)rem;
}

/* v <- A276086(v) */
static void A328318_step(A328318_big *v)
{
    if (v->len == 0) { A328318_set_small(v, 1); return; }
    size_t ecap = 64, ne = 0;
    uint32_t *ex = (uint32_t *)malloc(ecap * sizeof(uint32_t));
    if (!ex) abort();
    while (v->len > 0) {
        uint32_t p = A328318_prime(ne + 1);
        uint32_t r = A328318_div_small(v, p);
        if (ne == ecap) {
            ecap *= 2;
            ex = (uint32_t *)realloc(ex, ecap * sizeof(uint32_t));
            if (!ex) abort();
        }
        ex[ne++] = r;
    }
    A328318_set_small(v, 1);
    uint64_t acc = 1;
    for (size_t k = 0; k < ne; ++k) {
        uint32_t p = A328318_prime(k + 1);
        for (uint32_t j = 0; j < ex[k]; ++j) {
            if (acc * p > 0xFFFFFFFFULL) {
                A328318_mul_small(v, (uint32_t)acc);
                acc = 1;
            }
            acc *= p;
        }
    }
    if (acc > 1) A328318_mul_small(v, (uint32_t)acc);
    free(ex);
}

seq_t a(idx_t n)
{
    A328318_big v;
    v.d = NULL; v.len = 0; v.cap = 0;
    A328318_reserve(&v, 4);
    for (idx_t i = 0; i < n; ++i) A328318_step(&v);
    seq_t count = 0;
    size_t k = 1;
    while (v.len > 0) {
        uint32_t p = A328318_prime(k);
        if (A328318_div_small(&v, p) != 0) count++;
        ++k;
    }
    free(v.d);
    return count;
}
