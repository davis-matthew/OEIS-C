/*
 * A308633  Continued fraction for the decimal expansion of the concatenation
 *          of the terms of A051699 (distance from n to closest prime).
 * https://oeis.org/A308633
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  base, cofr, nonn, easy
 * Formula:   a(n) = n-th term of the continued fraction of x = 0.d0 d1 d2
 *            ..., the concatenation of A051699(0), A051699(1), ... (computed
 *            by Euclid's algorithm on the truncated decimal N/10^D with a
 *            bignum)
 * Range:     u8 n <= 16, u16 n <= 16, u32 n <= 81, u64 n <= 81, u128 n <= 81,
 *            big any n
 * Validated: partial, pass, 82 terms through n = 81 (2026-11-21)
 * Helpers:   is_prime, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/is_prime.h"
#include "../utils/mem.h"

static idx_t A051699_a(idx_t n)
{
    for (idx_t d = 0; ; ++d) {
        if (n >= d && is_prime(n - d))
            return d;
        if (is_prime(n + d))
            return d;
    }
}

static size_t cf_L;

static int cf_cmp(const uint32_t *x, const uint32_t *y)
{
    for (size_t i = cf_L; i-- > 0;) {
        if (x[i] != y[i]) return x[i] > y[i] ? 1 : -1;
    }
    return 0;
}

static void cf_sub(uint32_t *x, const uint32_t *y)
{
    uint64_t borrow = 0;
    for (size_t i = 0; i < cf_L; i++) {
        uint64_t v = (uint64_t)x[i] - y[i] - borrow;
        x[i] = (uint32_t)v;
        borrow = (v >> 63) & 1;
    }
}

static void cf_shr1(uint32_t *x)
{
    for (size_t i = 0; i < cf_L; i++) {
        x[i] = (x[i] >> 1) | (i + 1 < cf_L ? (x[i + 1] << 31) : 0);
    }
}

static void cf_shl(uint32_t *dst, const uint32_t *src, size_t k)
{
    size_t w = k / 32, b = k % 32;
    for (size_t i = cf_L; i-- > 0;) {
        uint32_t v = 0;
        if (i >= w) {
            v = src[i - w] << b;
            if (b && i >= w + 1) v |= src[i - w - 1] >> (32 - b);
        }
        dst[i] = v;
    }
}

static size_t cf_bitlen(const uint32_t *x)
{
    for (size_t i = cf_L; i-- > 0;) {
        if (x[i]) {
            size_t b = 0;
            uint32_t v = x[i];
            while (v) { b++; v >>= 1; }
            return i * 32 + b;
        }
    }
    return 0;
}

static void cf_mul_add(uint32_t *x, uint32_t m, uint32_t add)
{
    uint64_t carry = add;
    for (size_t i = 0; i < cf_L; i++) {
        uint64_t v = (uint64_t)x[i] * m + carry;
        x[i] = (uint32_t)v;
        carry = v >> 32;
    }
}

seq_t a(idx_t n)
{
    size_t D = (size_t)(20 * n + 300);
    cf_L = (size_t)(D * 3.33 / 32.0) + 6;
    unsigned char *dig = (unsigned char *)malloc(D + 16);
    size_t len = 0;
    for (idx_t m = 0; len < D; ++m) {
        idx_t v = A051699_a(m);
        unsigned char tmp[24];
        int t = 0;
        if (v == 0) tmp[t++] = 0;
        while (v) { tmp[t++] = (unsigned char)(v % 10); v /= 10; }
        while (t > 0) dig[len++] = tmp[--t];
    }
    uint32_t *A = (uint32_t *)calloc(cf_L, sizeof(uint32_t));
    uint32_t *B = (uint32_t *)calloc(cf_L, sizeof(uint32_t));
    uint32_t *T = (uint32_t *)calloc(cf_L, sizeof(uint32_t));
    for (size_t i = 0; i < D; i++) cf_mul_add(A, 10, dig[i]);
    B[0] = 1;
    for (size_t i = 0; i < D; i++) cf_mul_add(B, 10, 0);

    seq_t q = 0;
    for (idx_t i = 0; i <= n; i++) {
        q = 0;
        size_t la = cf_bitlen(A), lb = cf_bitlen(B);
        if (lb == 0) break;
        if (la >= lb) {
            size_t k = la - lb;
            cf_shl(T, B, k);
            if (cf_cmp(T, A) > 0) {
                if (k == 0) goto done_q;
                k--;
                cf_shr1(T);
            }
            for (size_t j = k + 1; j-- > 0;) {
                unsigned bit = 0;
                if (cf_cmp(A, T) >= 0) { cf_sub(A, T); bit = 1; }
                q = (q << 1) | (seq_t)bit;
                cf_shr1(T);
            }
        }
    done_q:;
        /* new (A,B) = (B, remainder) */
        uint32_t *tmp = A; A = B; B = tmp;
    }
    free(dig); free(A); free(B); free(T);
    return q;
}
