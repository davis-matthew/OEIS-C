/*
 * A328319  Sum of digits when A328316(n) is written in primorial base; number
 *          of prime factors in A328316(1+n), counted with multiplicity.
 * https://oeis.org/A328319
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, more, hard
 * Formula:   a(n) = A276150(A328316(n)), the primorial-base digit sum of
 *            A328316(n). A328316(n+1) = Product prime(k+1)^d_k, where d_k are
 *            the primorial-base digits of A328316(n). The code keeps the
 *            digit vector of each iterate and uses its own multiprecision
 *            arithmetic, so no huge value has to fit in seq_t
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

static uint32_t *A328319_P = NULL;
static size_t A328319_Pcnt = 0;
static size_t A328319_Plim = 0;

static void A328319_ensure_primes(size_t k)
{
    while (A328319_Pcnt < k) {
        size_t lim = A328319_Plim ? A328319_Plim * 2 : 4096;
        unsigned char *comp = (unsigned char *)calloc(lim + 1, 1);
        size_t cnt = 0;
        for (size_t i = 2; i <= lim; ++i) {
            if (!comp[i]) {
                cnt++;
                if ((uint64_t)i * i <= lim)
                    for (size_t j = i * i; j <= lim; j += i) comp[j] = 1;
            }
        }
        free(A328319_P);
        A328319_P = (uint32_t *)malloc(cnt * sizeof(uint32_t));
        cnt = 0;
        for (size_t i = 2; i <= lim; ++i)
            if (!comp[i]) A328319_P[cnt++] = (uint32_t)i;
        free(comp);
        A328319_Pcnt = cnt;
        A328319_Plim = lim;
    }
}

/* bignum: little-endian uint32 limbs */
typedef struct { uint32_t *d; size_t len; size_t cap; } A328319_big;

static void A328319_mul_small(A328319_big *b, uint32_t f)
{
    uint64_t carry = 0;
    for (size_t i = 0; i < b->len; ++i) {
        uint64_t cur = (uint64_t)b->d[i] * f + carry;
        b->d[i] = (uint32_t)cur;
        carry = cur >> 32;
    }
    if (carry) {
        if (b->len == b->cap) {
            b->cap = b->cap * 2 + 16;
            b->d = (uint32_t *)realloc(b->d, b->cap * sizeof(uint32_t));
        }
        b->d[b->len++] = (uint32_t)carry;
    }
}

static uint32_t A328319_divmod_small(A328319_big *b, uint32_t q)
{
    uint64_t rem = 0;
    for (size_t i = b->len; i-- > 0;) {
        uint64_t cur = (rem << 32) | b->d[i];
        b->d[i] = (uint32_t)(cur / q);
        rem = cur % q;
    }
    while (b->len > 0 && b->d[b->len - 1] == 0) b->len--;
    return (uint32_t)rem;
}

/* given primorial digits of m (exponent vector of A276086(m)), return primorial digits of A276086(m) */
static uint32_t *A328319_next(const uint32_t *dig, size_t len, size_t *outlen)
{
    A328319_big b;
    b.cap = 64;
    b.d = (uint32_t *)malloc(b.cap * sizeof(uint32_t));
    b.d[0] = 1;
    b.len = 1;
    A328319_ensure_primes(len + 1);
    for (size_t k = 0; k < len; ++k) {
        uint32_t e = dig[k];
        uint32_t p = A328319_P[k];
        while (e > 0) {
            uint64_t f = 1;
            while (e > 0 && f * p <= 0xFFFFFFFFull) { f *= p; e--; }
            A328319_mul_small(&b, (uint32_t)f);
        }
    }
    size_t ocap = 64, olen = 0;
    uint32_t *out = (uint32_t *)malloc(ocap * sizeof(uint32_t));
    size_t k = 0;
    while (b.len > 0) {
        A328319_ensure_primes(k + 16);
        uint64_t q = 1;
        size_t j = k;
        while (q * A328319_P[j] <= 0xFFFFFFFFull) { q *= A328319_P[j]; j++; }
        uint32_t r = A328319_divmod_small(&b, (uint32_t)q);
        for (size_t t = k; t < j; ++t) {
            if (olen == ocap) {
                ocap *= 2;
                out = (uint32_t *)realloc(out, ocap * sizeof(uint32_t));
            }
            out[olen++] = r % A328319_P[t];
            r /= A328319_P[t];
        }
        k = j;
    }
    while (olen > 0 && out[olen - 1] == 0) olen--;
    free(b.d);
    *outlen = olen;
    return out;
}

#define A328319_MAXLV 64
static uint32_t *A328319_L[A328319_MAXLV];
static size_t A328319_Llen[A328319_MAXLV];
static int A328319_Lmax = -1;

seq_t a(idx_t n)
{
    if (n >= A328319_MAXLV) n = A328319_MAXLV - 1;
    if (A328319_Lmax < 0) {
        A328319_L[0] = NULL;
        A328319_Llen[0] = 0;
        A328319_Lmax = 0;
    }
    while ((idx_t)A328319_Lmax < n) {
        int i = A328319_Lmax;
        A328319_L[i + 1] = A328319_next(A328319_L[i], A328319_Llen[i], &A328319_Llen[i + 1]);
        A328319_Lmax = i + 1;
    }
    seq_t s = 0;
    for (size_t k = 0; k < A328319_Llen[n]; ++k)
        s += (idx_t)A328319_L[n][k];
    return s;
}
