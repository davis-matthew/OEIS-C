/*
 * A328317  Smallest prime not dividing A328316(n), with a(0) = 1 by
 *          convention; Equally, for n > 0, smallest prime dividing
 *          A328316(1+n).
 * https://oeis.org/A328317
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, hard, more
 * Formula:   a(0) = 1; a(2k+1) = 2 (A328316 alternates parity: it is odd
 *            exactly at odd indices >= 1); for even n >= 2, a(n) =
 *            A326810(A328316(n-1)), which is the prime p_(k+1) for the lowest
 *            zero primorial-base digit k of A328316(n-1). A328316(n-1) is
 *            computed exactly with an internal bignum by iterating A27...
 * Range:     u8 n <= 13, u16 n <= 13, u32 n <= 13, u64 n <= 13, u128 n <= 13,
 *            big any n
 * Validated: partial, pass, 14 terms through n = 13 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

typedef struct { uint32_t *d; size_t len, cap; } A328317_bn;

static uint32_t *A328317_pr = NULL;
static size_t A328317_npr = 0;

static void A328317_init_primes(void)
{
    if (A328317_pr) return;
    const uint32_t LIM = 1000000u;
    unsigned char *s = (unsigned char *)calloc(LIM + 1, 1);
    size_t cnt = 0;
    for (uint32_t i = 2; i <= LIM; ++i) {
        if (!s[i]) {
            ++cnt;
            for (uint64_t j = (uint64_t)i * i; j <= LIM; j += i) s[j] = 1;
        }
    }
    A328317_pr = (uint32_t *)malloc(cnt * sizeof(uint32_t));
    size_t c = 0;
    for (uint32_t i = 2; i <= LIM; ++i) if (!s[i]) A328317_pr[c++] = i;
    A328317_npr = c;
    free(s);
}

static void A328317_reserve(A328317_bn *b, size_t c)
{
    if (c > b->cap) {
        size_t nc = b->cap ? b->cap * 2 : 16;
        while (nc < c) nc *= 2;
        b->d = (uint32_t *)realloc(b->d, nc * sizeof(uint32_t));
        b->cap = nc;
    }
}

static void A328317_mul_small(A328317_bn *b, uint32_t m)
{
    uint64_t carry = 0;
    for (size_t i = 0; i < b->len; ++i) {
        uint64_t t = (uint64_t)b->d[i] * m + carry;
        b->d[i] = (uint32_t)t;
        carry = t >> 32;
    }
    if (carry) {
        A328317_reserve(b, b->len + 1);
        b->d[b->len++] = (uint32_t)carry;
    }
}

static uint32_t A328317_divmod_small(A328317_bn *b, uint32_t m)
{
    uint64_t rem = 0;
    for (size_t i = b->len; i-- > 0;) {
        uint64_t cur = (rem << 32) | b->d[i];
        b->d[i] = (uint32_t)(cur / m);
        rem = cur % m;
    }
    while (b->len > 0 && b->d[b->len - 1] == 0) b->len--;
    return (uint32_t)rem;
}

/* v <- A276086(v) */
static void A328317_step(A328317_bn *v)
{
    A328317_bn r;
    r.d = NULL; r.len = 0; r.cap = 0;
    A328317_reserve(&r, 16);
    r.d[0] = 1; r.len = 1;
    size_t k = 0;
    while (v->len > 0 && k < A328317_npr) {
        uint32_t p = A328317_pr[k];
        uint32_t e = A328317_divmod_small(v, p);
        uint64_t chunk = 1;
        for (uint32_t j = 0; j < e; ++j) {
            if (chunk * p > 0xFFFFFFFFull) {
                A328317_mul_small(&r, (uint32_t)chunk);
                chunk = 1;
            }
            chunk *= p;
        }
        if (chunk > 1) A328317_mul_small(&r, (uint32_t)chunk);
        ++k;
    }
    free(v->d);
    *v = r;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    if (n & 1) return (seq_t)2;
    A328317_init_primes();
    A328317_bn v;
    v.d = NULL; v.len = 0; v.cap = 0;   /* v = 0 */
    for (idx_t i = 0; i + 1 < n; ++i) A328317_step(&v);
    size_t k = 0;
    uint32_t res = 0;
    while (v.len > 0 && k < A328317_npr) {
        uint32_t rem = A328317_divmod_small(&v, A328317_pr[k]);
        if (rem == 0) { res = A328317_pr[k]; break; }
        ++k;
    }
    if (res == 0) res = A328317_pr[k];
    free(v.d);
    return (seq_t)res;
}
