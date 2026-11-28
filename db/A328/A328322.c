/*
 * A328322  Maximal digit value used when A328316(n) is written in primorial
 *          base; maximal prime exponent in A328316(1+n).
 * https://oeis.org/A328322
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A328114(A328316(n)), where A328316(0) = 0 and A328316(n)
 *            = A276086(A328316(n-1)) = Product_k prime(k+1)^d_k for the
 *            primorial-base digits d_k of A328316(n-1). The iterates are kept
 *            as arbitrary-precision numbers in an internal bignum, and a(n)
 *            is their largest primorial-base digit
 * Range:     u8 n <= 9, u16 n <= 10, u32 n <= 11, u64 n <= 11, u128 n <= 11,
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

static uint32_t *A328322_P = NULL;
static size_t A328322_Pcnt = 0;
static size_t A328322_Plim = 0;

static void A328322_ensure_primes(size_t k)
{
    while (A328322_Pcnt < k) {
        size_t lim = A328322_Plim ? A328322_Plim * 2 : 262144;
        unsigned char *s = (unsigned char *)calloc(lim + 1, 1);
        size_t cnt = 0;
        for (size_t i = 2; i <= lim; ++i) {
            if (!s[i]) {
                ++cnt;
                if (i * i <= lim)
                    for (size_t j = i * i; j <= lim; j += i) s[j] = 1;
            }
        }
        free(A328322_P);
        A328322_P = (uint32_t *)malloc(cnt * sizeof(uint32_t));
        cnt = 0;
        for (size_t i = 2; i <= lim; ++i) if (!s[i]) A328322_P[cnt++] = (uint32_t)i;
        free(s);
        A328322_Pcnt = cnt;
        A328322_Plim = lim;
    }
}

static uint32_t A328322_prime(size_t i) /* 0-based: prime(i+1) */
{
    A328322_ensure_primes(i + 1);
    return A328322_P[i];
}

/* Divide bignum (little-endian uint32 limbs) by small d in place; return remainder. */
static uint32_t A328322_divsmall(uint32_t *x, size_t *L, uint32_t d)
{
    uint64_t r = 0;
    for (size_t i = *L; i-- > 0;) {
        uint64_t cur = (r << 32) | x[i];
        x[i] = (uint32_t)(cur / d);
        r = cur % d;
    }
    while (*L > 0 && x[*L - 1] == 0) --(*L);
    return (uint32_t)r;
}

static void A328322_mulsmall(uint32_t **x, size_t *L, size_t *cap, uint32_t f)
{
    uint64_t carry = 0;
    for (size_t i = 0; i < *L; ++i) {
        uint64_t cur = (uint64_t)(*x)[i] * f + carry;
        (*x)[i] = (uint32_t)cur;
        carry = cur >> 32;
    }
    if (carry) {
        if (*L == *cap) {
            *cap = *cap * 2 + 4;
            *x = (uint32_t *)realloc(*x, *cap * sizeof(uint32_t));
        }
        (*x)[(*L)++] = (uint32_t)carry;
    }
}

static void A328322_push(uint32_t **d, size_t *D, size_t *cap, uint32_t v)
{
    if (*D == *cap) {
        *cap = *cap * 2 + 16;
        *d = (uint32_t *)realloc(*d, *cap * sizeof(uint32_t));
    }
    (*d)[(*D)++] = v;
}

seq_t a(idx_t n)
{
    uint32_t *dig = NULL;
    size_t D = 0, dcap = 0;   /* primorial digits of current iterate (0 => none) */

    for (idx_t it = 0; it < n; ++it) {
        /* Build v = Product prime(k+1)^dig[k]. */
        size_t cap = 16, L = 1;
        uint32_t *x = (uint32_t *)malloc(cap * sizeof(uint32_t));
        x[0] = 1;
        uint64_t f = 1;
        for (size_t k = 0; k < D; ++k) {
            uint32_t e = dig[k];
            if (e == 0) continue;
            uint64_t p = A328322_prime(k);
            for (uint32_t j = 0; j < e; ++j) {
                if (f * p > 0xFFFFFFFFULL) {
                    A328322_mulsmall(&x, &L, &cap, (uint32_t)f);
                    f = 1;
                }
                f *= p;
            }
        }
        if (f > 1) A328322_mulsmall(&x, &L, &cap, (uint32_t)f);

        /* Convert v to primorial base digits. */
        D = 0;
        size_t k = 0;
        while (L > 0) {
            uint64_t p = A328322_prime(k);
            uint64_t q = A328322_prime(k + 1);
            if (p * q <= 0xFFFFFFFFULL) {
                uint32_t r = A328322_divsmall(x, &L, (uint32_t)(p * q));
                A328322_push(&dig, &D, &dcap, (uint32_t)(r % p));
                A328322_push(&dig, &D, &dcap, (uint32_t)(r / p));
                k += 2;
            } else {
                uint32_t r = A328322_divsmall(x, &L, (uint32_t)p);
                A328322_push(&dig, &D, &dcap, r);
                k += 1;
            }
        }
        free(x);
    }

    uint32_t best = 0;
    for (size_t k = 0; k < D; ++k) if (dig[k] > best) best = dig[k];
    free(dig);
    return (seq_t)best;
}
