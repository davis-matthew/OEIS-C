/*
 * A239806  Decimal expansion of a constant related to A000621.
 * https://oeis.org/A239806
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, cons
 * Formula:   a(n) = floor(10^(n+1) * C) mod 10, where C = 1/(A(r^2) +
 *            2*r^2*A'(r^2)), A(x) = 1/(1 - x*A(x^2)) is the g.f. of A000621
 *            (offset 0) and r is the root of r*A(r^2) = 1. A239806 = lim
 *            A000621(n)/A239804^n = C*r. Computed by fixed-point bignum
 *            Newton iteration, evaluating A(x) through the chain A(x),...
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 106 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define A239806_MAXK 48

static void A239806_mul(uint32_t *r, const uint32_t *a, const uint32_t *b, int L) {
    int F = L - 1;
    uint32_t *tmp = (uint32_t *)calloc((size_t)(2 * L + 1), sizeof(uint32_t));
    for (int i = 0; i < L; ++i) {
        uint64_t carry = 0;
        for (int j = 0; j < L; ++j) {
            uint64_t cur = (uint64_t)tmp[i + j] + (uint64_t)a[i] * b[j] + carry;
            tmp[i + j] = (uint32_t)cur;
            carry = cur >> 32;
        }
        tmp[i + L] = (uint32_t)carry;
    }
    for (int k = 0; k < L; ++k) r[k] = tmp[k + F];
    free(tmp);
}

static void A239806_add(uint32_t *r, const uint32_t *a, const uint32_t *b, int L) {
    uint64_t carry = 0;
    for (int k = 0; k < L; ++k) {
        uint64_t cur = (uint64_t)a[k] + b[k] + carry;
        r[k] = (uint32_t)cur;
        carry = cur >> 32;
    }
}

/* r = a - b, assumes a >= b */
static void A239806_sub(uint32_t *r, const uint32_t *a, const uint32_t *b, int L) {
    int64_t borrow = 0;
    for (int k = 0; k < L; ++k) {
        int64_t cur = (int64_t)a[k] - (int64_t)b[k] - borrow;
        if (cur < 0) { cur += ((int64_t)1 << 32); borrow = 1; } else borrow = 0;
        r[k] = (uint32_t)cur;
    }
}

static int A239806_cmp(const uint32_t *a, const uint32_t *b, int L) {
    for (int k = L - 1; k >= 0; --k) {
        if (a[k] != b[k]) return a[k] > b[k] ? 1 : -1;
    }
    return 0;
}

static void A239806_shl1(uint32_t *a, int L) {
    uint32_t carry = 0;
    for (int k = 0; k < L; ++k) {
        uint32_t nc = a[k] >> 31;
        a[k] = (a[k] << 1) | carry;
        carry = nc;
    }
}

/* r = 1/d in fixed point */
static void A239806_recip(uint32_t *r, const uint32_t *d, int L) {
    int F = L - 1;
    uint32_t *rem = (uint32_t *)calloc((size_t)(L + 1), sizeof(uint32_t));
    uint32_t *dd = (uint32_t *)calloc((size_t)(L + 1), sizeof(uint32_t));
    uint32_t *q = (uint32_t *)calloc((size_t)L, sizeof(uint32_t));
    for (int k = 0; k < L; ++k) dd[k] = d[k];
    for (long i = 64L * F; i >= 0; --i) {
        A239806_shl1(rem, L + 1);
        if (i == 64L * F) rem[0] |= 1;
        if (A239806_cmp(rem, dd, L + 1) >= 0) {
            A239806_sub(rem, rem, dd, L + 1);
            if (i < 32L * L) q[i / 32] |= ((uint32_t)1 << (i % 32));
        }
    }
    for (int k = 0; k < L; ++k) r[k] = q[k];
    free(rem); free(dd); free(q);
}

static uint8_t *A239806_digits = NULL;
static idx_t A239806_count = 0;

static void A239806_compute(idx_t m) {
    int F = (int)((m * 10 / 3 + 1 + 64) / 32 + 2);
    int L = F + 1;
    uint32_t *xs[A239806_MAXK + 1];
    for (int j = 0; j <= A239806_MAXK; ++j) xs[j] = (uint32_t *)calloc((size_t)L, sizeof(uint32_t));
    uint32_t *ONE = (uint32_t *)calloc((size_t)L, sizeof(uint32_t));
    uint32_t *P = (uint32_t *)calloc((size_t)L, sizeof(uint32_t));
    uint32_t *Q = (uint32_t *)calloc((size_t)L, sizeof(uint32_t));
    uint32_t *Pn = (uint32_t *)calloc((size_t)L, sizeof(uint32_t));
    uint32_t *Qn = (uint32_t *)calloc((size_t)L, sizeof(uint32_t));
    uint32_t *u = (uint32_t *)calloc((size_t)L, sizeof(uint32_t));
    uint32_t *t = (uint32_t *)calloc((size_t)L, sizeof(uint32_t));
    uint32_t *d = (uint32_t *)calloc((size_t)L, sizeof(uint32_t));
    uint32_t *rc = (uint32_t *)calloc((size_t)L, sizeof(uint32_t));
    uint32_t *dl = (uint32_t *)calloc((size_t)L, sizeof(uint32_t));
    uint32_t *u0 = (uint32_t *)calloc((size_t)L, sizeof(uint32_t));
    ONE[F] = 1;

    /* initial guess 0.5948 */
    {
        uint64_t g = (uint64_t)(0.5948 * 18446744073709551616.0);
        xs[0][F - 1] = (uint32_t)(g >> 32);
        xs[0][F - 2] = (uint32_t)g;
    }

    int iters = 0;
    for (long dg = 4; dg < (long)m + 40; dg *= 2) iters++;
    iters += 2;

    for (int it = 0; it <= iters; ++it) {
        int K = 0;
        while (K < A239806_MAXK) {
            A239806_mul(xs[K + 1], xs[K], xs[K], L);
            K++;
            int zero = 1;
            for (int k = 0; k < L; ++k) if (xs[K][k]) { zero = 0; break; }
            if (zero) break;
        }
        /* level K: P=1, Q=1 */
        memcpy(P, ONE, (size_t)L * 4);
        memcpy(Q, ONE, (size_t)L * 4);
        for (int j = K - 1; j >= 1; --j) {
            A239806_mul(t, xs[j + 1], Q, L);
            A239806_shl1(t, L);
            A239806_add(u, P, t, L);
            A239806_mul(t, xs[j], P, L);
            if (A239806_cmp(ONE, t, L) < 0) { memcpy(t, ONE, (size_t)L * 4); t[0] = 0; t[1] = t[1]; }
            A239806_sub(d, ONE, t, L);
            A239806_recip(Pn, d, L);
            A239806_mul(t, Pn, Pn, L);
            A239806_mul(Qn, t, u, L);
            memcpy(P, Pn, (size_t)L * 4);
            memcpy(Q, Qn, (size_t)L * 4);
        }
        A239806_mul(t, xs[1], Q, L);
        A239806_shl1(t, L);
        A239806_add(u0, P, t, L);
        if (it == iters) break;
        A239806_mul(t, xs[0], P, L);
        A239806_recip(rc, u0, L);
        if (A239806_cmp(t, ONE, L) <= 0) {
            A239806_sub(d, ONE, t, L);
            A239806_mul(dl, d, rc, L);
            A239806_add(xs[0], xs[0], dl, L);
        } else {
            A239806_sub(d, t, ONE, L);
            A239806_mul(dl, d, rc, L);
            A239806_sub(xs[0], xs[0], dl, L);
        }
    }
    A239806_recip(rc, u0, L);

    if (A239806_digits) free(A239806_digits);
    A239806_digits = (uint8_t *)malloc((size_t)m + 1);
    for (idx_t i = 0; i < m; ++i) {
        uint64_t carry = 0;
        for (int k = 0; k < F; ++k) {
            uint64_t cur = (uint64_t)rc[k] * 10 + carry;
            rc[k] = (uint32_t)cur;
            carry = cur >> 32;
        }
        A239806_digits[i] = (uint8_t)carry;
    }
    A239806_count = m;

    for (int j = 0; j <= A239806_MAXK; ++j) free(xs[j]);
    free(ONE); free(P); free(Q); free(Pn); free(Qn); free(u); free(t); free(d);
    free(rc); free(dl); free(u0);
}

seq_t a(idx_t n) {
    if (n >= A239806_count) {
        idx_t m = n + 1;
        if (m < 2 * A239806_count) m = 2 * A239806_count;
        if (m < 128) m = 128;
        A239806_compute(m);
    }
    return (seq_t)A239806_digits[n];
}
