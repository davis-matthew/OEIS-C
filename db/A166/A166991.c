/*
 * A166991  G.f.: A(x) = exp( Sum_{n>=1} A000172(n)*x^n/(2*n) ) where Franel
 *          number A000172(n) = Sum_{k=0..n} C(n,k)^3.
 * https://oeis.org/A166991
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (1/n) * Sum_{k=1..n} (A000172(k)/2) * a(n-k), a(0) = 1,
 *            with A000172 by (m+1)^2*F(m+1) = (7*m^2+7*m+2)*F(m) +
 *            8*m^2*F(m-1), F(0)=1, F(1)=2
 * Range:     u8 n <= 4, u16 n <= 8, u32 n <= 13, u64 n <= 25, u128 n <= 47,
 *            big any n
 * Validated: full, pass, 501 terms through n = 500 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

static bool A166991_is_fixed_width(void)
{
    seq_t t = 1;
    int i;
    for (i = 0; i < 256; i++) {
        t *= 2;
        if (t == 0)
            return true;
    }
    return false;
}

/* ---- small fixed-length limb arithmetic (uint32 limbs, little-endian) ---- */
static int A166991_len(const uint32_t *x, int L)
{
    while (L > 0 && x[L - 1] == 0)
        L--;
    return L;
}

static void A166991_mulsmall(uint32_t *x, int L, uint64_t m)
{
    uint64_t carry = 0;
    int j;
    for (j = 0; j < L; j++) {
        uint64_t t = (uint64_t)x[j] * m + carry;
        x[j] = (uint32_t)t;
        carry = t >> 32;
    }
}

static void A166991_divsmall(uint32_t *x, int L, uint64_t d)
{
    uint64_t rem = 0;
    int j;
    for (j = L - 1; j >= 0; j--) {
        uint64_t cur = (rem << 32) | x[j];
        x[j] = (uint32_t)(cur / d);
        rem = cur % d;
    }
}

static void A166991_add(uint32_t *x, const uint32_t *y, int L)
{
    uint64_t carry = 0;
    int j;
    for (j = 0; j < L; j++) {
        uint64_t t = (uint64_t)x[j] + y[j] + carry;
        x[j] = (uint32_t)t;
        carry = t >> 32;
    }
}

static void A166991_muladd(uint32_t *acc, const uint32_t *x, const uint32_t *y, int L)
{
    int xl = A166991_len(x, L), yl = A166991_len(y, L);
    int i, j;
    for (i = 0; i < xl; i++) {
        uint64_t carry = 0, xi = x[i];
        if (xi == 0)
            continue;
        for (j = 0; j < yl && i + j < L; j++) {
            uint64_t t = (uint64_t)acc[i + j] + xi * y[j] + carry;
            acc[i + j] = (uint32_t)t;
            carry = t >> 32;
        }
        for (j = i + yl; j < L && carry; j++) {
            uint64_t t = (uint64_t)acc[j] + carry;
            acc[j] = (uint32_t)t;
            carry = t >> 32;
        }
    }
}

static seq_t A166991_fixed(idx_t n)
{
    int L = (int)((3 * n + 64) / 32 + 3);
    size_t N = (size_t)n + 1;
    uint32_t *F = (uint32_t *)calloc(N * (size_t)L, sizeof(uint32_t));
    uint32_t *R = (uint32_t *)calloc(N * (size_t)L, sizeof(uint32_t));
    uint32_t *t1 = (uint32_t *)calloc((size_t)L, sizeof(uint32_t));
    uint32_t *t2 = (uint32_t *)calloc((size_t)L, sizeof(uint32_t));
    seq_t res = 0;
    idx_t i, k;
    int j, b;

    /* Franel numbers F[k] */
    F[0] = 1;
    if (n >= 1)
        F[L] = 2;
    for (i = 1; i + 1 <= n; i++) {
        uint64_t m = (uint64_t)i;
        memcpy(t1, F + (size_t)i * L, sizeof(uint32_t) * (size_t)L);
        A166991_mulsmall(t1, L, 7 * m * m + 7 * m + 2);
        memcpy(t2, F + (size_t)(i - 1) * L, sizeof(uint32_t) * (size_t)L);
        A166991_mulsmall(t2, L, 8 * m * m);
        A166991_add(t1, t2, L);
        A166991_divsmall(t1, L, (m + 1) * (m + 1));
        memcpy(F + (size_t)(i + 1) * L, t1, sizeof(uint32_t) * (size_t)L);
    }
    /* halve: h[k] = F[k]/2 (k >= 1) */
    for (k = 1; k <= n; k++)
        A166991_divsmall(F + (size_t)k * L, L, 2);

    R[0] = 1;
    for (i = 1; i <= n; i++) {
        uint32_t *acc = R + (size_t)i * L;
        for (k = 1; k <= i; k++)
            A166991_muladd(acc, F + (size_t)k * L, R + (size_t)(i - k) * L, L);
        A166991_divsmall(acc, L, (uint64_t)i);
    }

    {
        const uint32_t *x = R + (size_t)n * L;
        for (j = L - 1; j >= 0; j--) {
            for (b = 3; b >= 0; b--) {
                res = res * 256;
                res = res + (seq_t)((x[j] >> (8 * b)) & 0xFFu);
            }
        }
    }
    free(F);
    free(R);
    free(t1);
    free(t2);
    return res;
}

static seq_t A166991_big(idx_t n)
{
    seq_t *h = mem_new(seq_t, (size_t)n + 1);
    seq_t *r = mem_new(seq_t, (size_t)n + 1);
    seq_t res, prev, cur, next, m;
    idx_t i, k;

    if (n >= 1) {
        prev = 1;
        cur = 2;
        h[1] = 1;
        for (i = 1; i + 1 <= n; i++) {
            m = (seq_t)i;
            next = ((7 * m * m + 7 * m + 2) * cur + 8 * m * m * prev)
                   / ((m + 1) * (m + 1));
            prev = cur;
            cur = next;
            h[i + 1] = cur / 2;
        }
    }
    r[0] = 1;
    for (i = 1; i <= n; i++) {
        seq_t s = 0;
        for (k = 1; k <= i; k++)
            s += h[k] * r[i - k];
        r[i] = s / (seq_t)i;
    }
    res = r[n];
    mem_free(h);
    mem_free(r);
    return res;
}

seq_t a(idx_t n)
{
    if (A166991_is_fixed_width())
        return A166991_fixed(n);
    return A166991_big(n);
}
