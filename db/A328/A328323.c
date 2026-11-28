/*
 * A328323  a(n) = gcd(A328316(n),A328316(1+n)).
 * https://oeis.org/A328323
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = gcd(A328316(n), A328316(n+1)) = Product_k
 *            prime(k+1)^min(d_k(A328316(n)), d_k(A328316(n-1))), where d_k(m)
 *            are the primorial-base digits of m (since A328316(n+1) =
 *            A276086(A328316(n)) and the exponents of A328316(n) are the
 *            primorial digits of A328316(n-1)); a(0) = 1. Iterates are
 *            carried...
 * Range:     u8 n <= 7, u16 n <= 8, u32 n <= 8, u64 n <= 9, u128 n <= 9,
 *            big any n
 * Validated: full, pass, 11 terms through n = 10 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#define A328323_PLIM 300000u

static uint32_t *A328323_pr = NULL;
static size_t A328323_prcnt = 0;

static void A328323_init_primes(void)
{
    if (A328323_pr) return;
    uint32_t L = A328323_PLIM;
    unsigned char *comp = (unsigned char *)calloc(L + 1, 1);
    size_t cnt = 0;
    for (uint32_t i = 2; i <= L; ++i) {
        if (!comp[i]) {
            ++cnt;
            if ((uint64_t)i * i <= L)
                for (uint32_t j = i * i; j <= L; j += i) comp[j] = 1;
        }
    }
    A328323_pr = (uint32_t *)malloc(cnt * sizeof(uint32_t));
    size_t c = 0;
    for (uint32_t i = 2; i <= L; ++i) if (!comp[i]) A328323_pr[c++] = i;
    A328323_prcnt = cnt;
    free(comp);
}

/* Build x = Product_k prime(k+1)^D[k] as little-endian 32-bit limbs. */
static uint32_t *A328323_build(const uint32_t *D, size_t dlen, size_t *xlen)
{
    size_t cap = 4, len = 1;
    uint32_t *x = (uint32_t *)malloc(cap * sizeof(uint32_t));
    x[0] = 1;
    for (size_t k = 0; k < dlen && k < A328323_prcnt; ++k) {
        uint64_t p = A328323_pr[k];
        for (uint32_t j = 0; j < D[k]; ++j) {
            uint64_t carry = 0;
            for (size_t i = 0; i < len; ++i) {
                uint64_t t = (uint64_t)x[i] * p + carry;
                x[i] = (uint32_t)t;
                carry = t >> 32;
            }
            if (carry) {
                if (len == cap) {
                    cap *= 2;
                    x = (uint32_t *)realloc(x, cap * sizeof(uint32_t));
                }
                x[len++] = (uint32_t)carry;
            }
        }
    }
    *xlen = len;
    return x;
}

/* Primorial-base digits of x (destroys x). */
static uint32_t *A328323_digits(uint32_t *x, size_t len, size_t *dlen)
{
    while (len > 0 && x[len - 1] == 0) --len;
    size_t cap = 16, n = 0;
    uint32_t *D = (uint32_t *)malloc(cap * sizeof(uint32_t));
    size_t k = 0;
    while (len > 0 && k < A328323_prcnt) {
        uint64_t p = A328323_pr[k], r = 0;
        for (size_t i = len; i-- > 0;) {
            uint64_t cur = (r << 32) | x[i];
            x[i] = (uint32_t)(cur / p);
            r = cur % p;
        }
        while (len > 0 && x[len - 1] == 0) --len;
        if (n == cap) {
            cap *= 2;
            D = (uint32_t *)realloc(D, cap * sizeof(uint32_t));
        }
        D[n++] = (uint32_t)r;
        ++k;
    }
    *dlen = n;
    return D;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    A328323_init_primes();

    /* D_cur = digits of x_i, starting with x_0 = 0 (no digits). */
    uint32_t *Dprev = NULL, *Dcur = NULL;
    size_t lprev = 0, lcur = 0;
    for (idx_t i = 1; i <= n; ++i) {
        free(Dprev);
        Dprev = Dcur; lprev = lcur;
        size_t xl = 0;
        uint32_t *x = A328323_build(Dprev, lprev, &xl);
        Dcur = A328323_digits(x, xl, &lcur);
        free(x);
    }

    seq_t result = (seq_t)1;
    size_t m = lcur < lprev ? lcur : lprev;
    for (size_t k = 0; k < m; ++k) {
        uint32_t e = Dcur[k] < Dprev[k] ? Dcur[k] : Dprev[k];
        for (uint32_t j = 0; j < e; ++j) result *= (seq_t)A328323_pr[k];
    }
    free(Dprev);
    free(Dcur);
    return result;
}
