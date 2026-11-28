/*
 * A119759  a(1) = 1; a(n) is the smallest number k larger than a(n-1) such
 *          that k*A002110(n)^3 - 1 is prime.
 * https://oeis.org/A119759
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 1; for n >= 2, a(n) = smallest k > a(n-1) such that
 *            k*A002110(n)^3 - 1 is prime. Computed by search: multiprecision
 *            k*primorial(n)^3 - 1, trial-division sieve, then a base-2 Fermat
 *            PRP test using Montgomery multiplication (exact deterministic
 *            test when it fits in 64 bits)
 * Range:     u8 n <= 24, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "../utils/is_prime_u64.h"

#define A119759_LIM 520
#define A119759_MAXN 440
#define A119759_SIEVE 5000

static uint32_t a119759_pr[A119759_SIEVE];
static int a119759_npr = 0;
static uint32_t a119759_P[A119759_LIM], a119759_T[A119759_LIM];
static uint32_t a119759_P3[A119759_LIM], a119759_N[A119759_LIM];
static int a119759_plen = 0, a119759_p3len = 0, a119759_nlen = 0;
static uint32_t a119759_pm[A119759_SIEVE];

static void a119759_sieve(void)
{
    static unsigned char comp[A119759_SIEVE + 1];
    int i, j;
    memset(comp, 0, sizeof(comp));
    for (i = 2; i <= A119759_SIEVE; i++) {
        if (comp[i]) continue;
        a119759_pr[a119759_npr++] = (uint32_t)i;
        for (j = i * i; j <= A119759_SIEVE; j += i) comp[j] = 1;
    }
}

static int a119759_trim(const uint32_t *x, int len)
{
    while (len > 1 && x[len - 1] == 0) len--;
    return len;
}

static int a119759_mul_small(uint32_t *x, int len, uint32_t m)
{
    uint64_t carry = 0;
    int i;
    for (i = 0; i < len; i++) {
        uint64_t t = (uint64_t)x[i] * m + carry;
        x[i] = (uint32_t)t;
        carry = t >> 32;
    }
    if (carry) x[len++] = (uint32_t)carry;
    return len;
}

static int a119759_mul_full(const uint32_t *a, int al, const uint32_t *b, int bl, uint32_t *c)
{
    int i, j;
    for (i = 0; i < al + bl; i++) c[i] = 0;
    for (i = 0; i < al; i++) {
        uint64_t carry = 0;
        for (j = 0; j < bl; j++) {
            uint64_t t = (uint64_t)a[i] * b[j] + c[i + j] + carry;
            c[i + j] = (uint32_t)t;
            carry = t >> 32;
        }
        c[i + bl] = (uint32_t)carry;
    }
    return a119759_trim(c, al + bl);
}

static bool a119759_ge(const uint32_t *x, const uint32_t *y, int len)
{
    int i;
    for (i = len - 1; i >= 0; i--) {
        if (x[i] != y[i]) return x[i] > y[i];
    }
    return true;
}

static void a119759_sub(uint32_t *x, const uint32_t *y, int len)
{
    uint64_t borrow = 0;
    int i;
    for (i = 0; i < len; i++) {
        uint64_t t = (uint64_t)x[i] - y[i] - borrow;
        x[i] = (uint32_t)t;
        borrow = (t >> 63) & 1;
    }
}

static void a119759_dbl(uint32_t *x, const uint32_t *N, int len)
{
    uint32_t carry = 0;
    int j;
    for (j = 0; j < len; j++) {
        uint32_t v = x[j];
        x[j] = (v << 1) | carry;
        carry = v >> 31;
    }
    if (carry || a119759_ge(x, N, len)) a119759_sub(x, N, len);
}

static void a119759_mont(uint32_t *x, const uint32_t *N, int len, uint32_t ninv)
{
    static uint32_t t[A119759_LIM + 2];
    int i, j;
    for (i = 0; i < len + 2; i++) t[i] = 0;
    for (i = 0; i < len; i++) {
        uint64_t C = 0, tmp;
        uint32_t m;
        uint32_t bi = x[i];
        for (j = 0; j < len; j++) {
            tmp = (uint64_t)t[j] + (uint64_t)x[j] * bi + C;
            t[j] = (uint32_t)tmp;
            C = tmp >> 32;
        }
        tmp = (uint64_t)t[len] + C;
        t[len] = (uint32_t)tmp;
        t[len + 1] = (uint32_t)(tmp >> 32);
        m = t[0] * ninv;
        tmp = (uint64_t)t[0] + (uint64_t)m * N[0];
        C = tmp >> 32;
        for (j = 1; j < len; j++) {
            tmp = (uint64_t)t[j] + (uint64_t)m * N[j] + C;
            t[j - 1] = (uint32_t)tmp;
            C = tmp >> 32;
        }
        tmp = (uint64_t)t[len] + C;
        t[len - 1] = (uint32_t)tmp;
        C = tmp >> 32;
        t[len] = t[len + 1] + (uint32_t)C;
        t[len + 1] = 0;
    }
    if (t[len] || a119759_ge(t, N, len)) a119759_sub(t, N, len);
    for (i = 0; i < len; i++) x[i] = t[i];
}

static bool a119759_fermat(const uint32_t *N, int len)
{
    static uint32_t x[A119759_LIM], r1[A119759_LIM];
    uint32_t inv = N[0], ninv;
    int i, b, hb, k;
    for (k = 0; k < 5; k++) inv *= 2u - N[0] * inv;
    ninv = (uint32_t)(0u - inv);
    for (i = 0; i < len; i++) x[i] = 0;
    x[0] = 1;
    for (i = 0; i < 32 * len; i++) a119759_dbl(x, N, len);
    for (i = 0; i < len; i++) r1[i] = x[i];
    hb = 31;
    while (hb > 0 && !((N[len - 1] >> hb) & 1u)) hb--;
    for (i = len - 1; i >= 0; i--) {
        for (b = (i == len - 1 ? hb : 31); b >= 0; b--) {
            a119759_mont(x, N, len, ninv);
            if (((N[i] >> b) & 1u) && !(i == 0 && b == 0))
                a119759_dbl(x, N, len);
        }
    }
    for (i = 0; i < len; i++)
        if (x[i] != r1[i]) return false;
    return true;
}

static bool a119759_test(uint64_t k, int m)
{
    int i;
    uint64_t borrow;
    for (i = 0; i < a119759_p3len; i++) a119759_N[i] = a119759_P3[i];
    a119759_nlen = a119759_mul_small(a119759_N, a119759_p3len, (uint32_t)k);
    borrow = 1;
    for (i = 0; i < a119759_nlen && borrow; i++) {
        uint64_t t = (uint64_t)a119759_N[i] - borrow;
        a119759_N[i] = (uint32_t)t;
        borrow = (t >> 63) & 1;
    }
    a119759_nlen = a119759_trim(a119759_N, a119759_nlen);
    if (a119759_nlen <= 2) {
        uint64_t v = a119759_N[0];
        if (a119759_nlen == 2) v |= (uint64_t)a119759_N[1] << 32;
        return is_prime_u64(v);
    }
    for (i = m; i < a119759_npr; i++) {
        uint64_t q = a119759_pr[i];
        if (((k % q) * a119759_pm[i] + q - 1) % q == 0) return false;
    }
    return a119759_fermat(a119759_N, a119759_nlen);
}

seq_t a(idx_t n)
{
    static uint64_t vals[A119759_MAXN + 1];
    static idx_t have = 0;
    if (n < 1) return 1;
    if (n > A119759_MAXN) return 0;
    if (have == 0) {
        a119759_sieve();
        a119759_P[0] = 2;
        a119759_plen = 1;
        vals[1] = 1;
        have = 1;
    }
    while (have < n) {
        int m = (int)have + 1, i, j;
        uint64_t k;
        a119759_plen = a119759_mul_small(a119759_P, a119759_plen, a119759_pr[m - 1]);
        {
            int tl = a119759_mul_full(a119759_P, a119759_plen, a119759_P, a119759_plen, a119759_T);
            a119759_p3len = a119759_mul_full(a119759_T, tl, a119759_P, a119759_plen, a119759_P3);
        }
        for (i = m; i < a119759_npr; i++) {
            uint64_t q = a119759_pr[i], r = 0;
            for (j = a119759_p3len - 1; j >= 0; j--)
                r = ((r << 32) | a119759_P3[j]) % q;
            a119759_pm[i] = (uint32_t)r;
        }
        k = vals[m - 1] + 1;
        while (!a119759_test(k, m)) k++;
        vals[m] = k;
        have = (idx_t)m;
    }
    return (seq_t)vals[n];
}
