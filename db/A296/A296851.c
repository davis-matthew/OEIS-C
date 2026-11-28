/*
 * A296851  Decimal expansion of limiting power-ratio for A296849; see
 *          Comments.
 * https://oeis.org/A296851
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy, cons
 * Formula:   L = lim a(n)/(1+sqrt(2))^n with A296849(n) = 2*a(n-1) + a(n-2) +
 *            b(n), a(0)=1, a(1)=2, b = complement of a (b(0..2)=3,4,5); the
 *            code computes digit n of L as digit n-1 after the decimal point,
 *            using big-integer long division of a(N) by the Pell-Lucas number
 *            H(N) = (1+sqrt2)^N + (1-sqrt2)^N for a...
 * Range:     u8 n <= 86, u16 n <= 86, u32 n <= 86, u64 n <= 86, u128 n <= 86,
 *            big any n
 * Validated: partial, pass, 86 terms through n = 86 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdint.h>

#define A296851_BASE 1000000000u

/* x += y (W limbs) */
static void A296851_add(uint32_t *x, const uint32_t *y, size_t W)
{
    uint32_t carry = 0;
    for (size_t i = 0; i < W; i++) {
        uint32_t s = x[i] + y[i] + carry;
        if (s >= A296851_BASE) { s -= A296851_BASE; carry = 1; } else carry = 0;
        x[i] = s;
    }
}

/* x += small v (v < 2^32 - 1e9 safe: we use 64-bit) */
static void A296851_add_small(uint32_t *x, uint64_t v, size_t W)
{
    uint64_t carry = v;
    for (size_t i = 0; i < W && carry; i++) {
        uint64_t s = (uint64_t)x[i] + carry;
        x[i] = (uint32_t)(s % A296851_BASE);
        carry = s / A296851_BASE;
    }
}

static bool A296851_ge(const uint32_t *x, const uint32_t *y, size_t W)
{
    for (size_t i = W; i-- > 0;) {
        if (x[i] != y[i]) return x[i] > y[i];
    }
    return true;
}

static void A296851_sub(uint32_t *x, const uint32_t *y, size_t W)
{
    int borrow = 0;
    for (size_t i = 0; i < W; i++) {
        int64_t d = (int64_t)x[i] - (int64_t)y[i] - borrow;
        if (d < 0) { d += A296851_BASE; borrow = 1; } else borrow = 0;
        x[i] = (uint32_t)d;
    }
}

static void A296851_mul10(uint32_t *x, size_t W)
{
    uint64_t carry = 0;
    for (size_t i = 0; i < W; i++) {
        uint64_t v = (uint64_t)x[i] * 10u + carry;
        x[i] = (uint32_t)(v % A296851_BASE);
        carry = v / A296851_BASE;
    }
}

seq_t a(idx_t n)
{
    const uint64_t BIG = 1000000000000000ULL;
    size_t nn = (size_t)n;
    size_t D = nn + 25;
    size_t N = D * 100 / 38 + 8;
    size_t W = D / 9 + 8;

    uint32_t *a0 = (uint32_t *)calloc(W, sizeof(uint32_t));
    uint32_t *a1 = (uint32_t *)calloc(W, sizeof(uint32_t));
    uint32_t *a2 = (uint32_t *)calloc(W, sizeof(uint32_t));
    uint32_t *h0 = (uint32_t *)calloc(W, sizeof(uint32_t));
    uint32_t *h1 = (uint32_t *)calloc(W, sizeof(uint32_t));
    uint32_t *h2 = (uint32_t *)calloc(W, sizeof(uint32_t));

    /* small a values for complement membership */
    uint64_t as[128];
    size_t cnt = 0;
    uint64_t s0 = 1, s1 = 2;
    as[cnt++] = 1;
    as[cnt++] = 2;

    a0[0] = 1; /* a(0) */
    a1[0] = 2; /* a(1) */
    uint64_t cand = 6;

    for (size_t i = 2; i <= N; i++) {
        uint64_t b;
        if (i == 2) {
            b = 5;
        } else {
            for (;;) {
                bool used = false;
                for (size_t j = 0; j < cnt; j++) {
                    if (as[j] == cand) { used = true; break; }
                }
                if (!used) break;
                cand++;
            }
            b = cand;
            cand++;
        }
        /* a2 = 2*a1 + a0 + b */
        for (size_t k = 0; k < W; k++) a2[k] = a1[k];
        A296851_add(a2, a1, W);
        A296851_add(a2, a0, W);
        A296851_add_small(a2, b, W);
        uint64_t s2;
        if (s1 >= BIG || s0 >= BIG) s2 = BIG;
        else {
            s2 = 2 * s1 + s0 + b;
            if (s2 >= BIG) s2 = BIG;
        }
        if (s2 < BIG && cnt < 128) as[cnt++] = s2;
        uint32_t *t = a0; a0 = a1; a1 = a2; a2 = t;
        s0 = s1; s1 = s2;
    }
    /* a1 now holds a(N) */

    /* H(0)=2, H(1)=2, H(k)=2H(k-1)+H(k-2) */
    h0[0] = 2;
    h1[0] = 2;
    for (size_t i = 2; i <= N; i++) {
        for (size_t k = 0; k < W; k++) h2[k] = h1[k];
        A296851_add(h2, h1, W);
        A296851_add(h2, h0, W);
        uint32_t *t = h0; h0 = h1; h1 = h2; h2 = t;
    }
    /* h1 holds H(N) */

    unsigned q = 0;
    for (size_t k = 1; k <= nn; k++) {
        q = 0;
        while (A296851_ge(a1, h1, W)) {
            A296851_sub(a1, h1, W);
            q++;
        }
        if (k == nn) break;
        A296851_mul10(a1, W);
    }

    free(a0); free(a1); free(a2);
    free(h0); free(h1); free(h2);
    return (seq_t)(q % 10);
}
