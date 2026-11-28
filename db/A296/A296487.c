/*
 * A296487  Decimal expansion of ratio-sum for A293076; see Comments.
 * https://oeis.org/A296487
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy, cons
 * Formula:   a(n) = n-th decimal digit of Sum_{k>=1} |A293076(k)/A293076(k-1)
 *            - phi|, phi=(1+sqrt(5))/2; A293076: a(k)=a(k-1)+a(k-2)+b(k-2),
 *            a(0)=1, a(1)=3, b(0)=2, b(1)=4, b(k)=least positive integer not
 *            yet used; computed in fixed-point big integers (base 1e9 limbs)
 * Range:     u8 n <= 86, u16 n <= 86, u32 n <= 86, u64 n <= 86, u128 n <= 86,
 *            big any n
 * Validated: partial, pass, 86 terms through n = 86 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdint.h>

/* ---------- golden ratio digits (A001622) ---------- */
static int phi_cmp(const uint32_t *a, const uint32_t *b, size_t L) {
    for (size_t i = L; i > 0; i--) {
        if (a[i - 1] < b[i - 1]) return -1;
        if (a[i - 1] > b[i - 1]) return 1;
    }
    return 0;
}

#define PHI_BASE 1000000000u

static void phi_mul_small(uint32_t *x, size_t L, uint32_t m) {
    uint64_t carry = 0;
    for (size_t i = 0; i < L; i++) {
        uint64_t v = (uint64_t)x[i] * m + carry;
        x[i] = (uint32_t)(v % PHI_BASE);
        carry = v / PHI_BASE;
    }
}

static void phi_add_small(uint32_t *x, size_t L, uint32_t v) {
    uint64_t carry = v;
    for (size_t i = 0; i < L && carry; i++) {
        uint64_t s = (uint64_t)x[i] + carry;
        x[i] = (uint32_t)(s % PHI_BASE);
        carry = s / PHI_BASE;
    }
}

static void phi_sub(uint32_t *a, const uint32_t *b, size_t L) {
    int64_t borrow = 0;
    for (size_t i = 0; i < L; i++) {
        int64_t v = (int64_t)a[i] - (int64_t)b[i] - borrow;
        if (v < 0) { v += PHI_BASE; borrow = 1; } else borrow = 0;
        a[i] = (uint32_t)v;
    }
}

static uint8_t *phi_digits = NULL;
static size_t phi_have = 0;

static void phi_compute(size_t M) {
    size_t L = M / 9 + 4;
    uint32_t *p = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *r = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *d = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *t = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint8_t *s = (uint8_t *)malloc(M);
    uint8_t *out = (uint8_t *)malloc(M);

    for (size_t i = 0; i < M; i++) {
        phi_mul_small(r, L, 100);
        phi_add_small(r, L, i == 0 ? 5 : 0);
        memcpy(d, p, L * sizeof(uint32_t));
        phi_mul_small(d, L, 20);
        uint32_t lo = 0, hi = 9;
        while (lo < hi) {
            uint32_t mid = (lo + hi + 1) / 2;
            memcpy(t, d, L * sizeof(uint32_t));
            phi_add_small(t, L, mid);
            phi_mul_small(t, L, mid);
            if (phi_cmp(t, r, L) <= 0) lo = mid; else hi = mid - 1;
        }
        memcpy(t, d, L * sizeof(uint32_t));
        phi_add_small(t, L, lo);
        phi_mul_small(t, L, lo);
        phi_sub(r, t, L);
        phi_mul_small(p, L, 10);
        phi_add_small(p, L, lo);
        s[i] = (uint8_t)lo;
    }

    s[0] += 1;
    unsigned rem = 0;
    for (size_t i = 0; i < M; i++) {
        unsigned v = rem * 10 + s[i];
        out[i] = (uint8_t)(v / 2);
        rem = v % 2;
    }

    free(p); free(r); free(d); free(t); free(s);
    free(phi_digits);
    phi_digits = out;
    phi_have = M;
}

static int phi_digit(size_t n) { /* n >= 1 */
    if ((size_t)n + 5 > phi_have) {
        size_t M = phi_have * 2;
        if (M < (size_t)n + 20) M = (size_t)n + 20;
        if (M < 64) M = 64;
        phi_compute(M);
    }
    return phi_digits[n - 1];
}

/* ---------- ratio-sum digits ---------- */
static uint8_t *rs_digits = NULL;
static size_t rs_have = 0;

static int rs_cmp(const uint32_t *a, const uint32_t *b, size_t L) {
    for (size_t i = L; i > 0; i--) {
        if (a[i - 1] < b[i - 1]) return -1;
        if (a[i - 1] > b[i - 1]) return 1;
    }
    return 0;
}

static void rs_sub(uint32_t *a, const uint32_t *b, size_t L) {
    int64_t borrow = 0;
    for (size_t i = 0; i < L; i++) {
        int64_t v = (int64_t)a[i] - (int64_t)b[i] - borrow;
        if (v < 0) { v += 1000000000; borrow = 1; } else borrow = 0;
        a[i] = (uint32_t)v;
    }
}

static void rs_mul_add_small(uint32_t *x, size_t L, uint32_t m, uint32_t add) {
    uint64_t carry = add;
    for (size_t i = 0; i < L; i++) {
        uint64_t v = (uint64_t)x[i] * m + carry;
        x[i] = (uint32_t)(v % 1000000000u);
        carry = v / 1000000000u;
    }
}

static void rs_compute(size_t n) {
    static const uint32_t p10[9] = {1, 10, 100, 1000, 10000, 100000, 1000000, 10000000, 100000000};
    size_t Fl = (n + 38) / 9;
    size_t F = 9 * Fl;
    size_t N = (F + 10) * 5 + 60;
    size_t LEN = N / 40 + 6;
    size_t L1 = LEN + 1;
    size_t W = Fl + LEN + 4;
    size_t M = 2 * N + 200;

    phi_digit(F + 1);
    uint32_t *P = (uint32_t *)calloc(W, 4);
    for (size_t l = 0; l <= Fl; l++)
        for (size_t q = 0; q < 9; q++) {
            size_t p = 9 * l + q;
            if (p > F) break;
            P[l] += (uint32_t)phi_digit(F - p + 1) * p10[q];
        }

    uint32_t *b0 = (uint32_t *)calloc(L1, 4); /* a(i-2) */
    uint32_t *b1 = (uint32_t *)calloc(L1, 4); /* a(i-1) */
    uint32_t *b2 = (uint32_t *)calloc(L1, 4); /* a(i)   */
    uint32_t *X = (uint32_t *)calloc(W, 4);
    uint32_t *Z = (uint32_t *)calloc(W, 4);
    uint32_t *Q = (uint32_t *)calloc(W, 4);
    uint32_t *S = (uint32_t *)calloc(W, 4);
    uint32_t *R = (uint32_t *)calloc(L1, 4);
    uint8_t *used = (uint8_t *)calloc(M + 1, 1);
    uint32_t *bb = (uint32_t *)calloc(N + 2, 4);
    uint64_t s0 = 1, s1 = 3; /* saturating copies of a(i-2), a(i-1) */
    size_t cand = 1;

    b0[0] = 1; b1[0] = 3;
    bb[0] = 2; bb[1] = 4;
    used[1] = used[2] = used[3] = used[4] = 1;

    for (size_t i = 1; i <= N; i++) {
        if (i >= 2) {
            /* b2 = b1 + b0 + bb[i-2] */
            uint64_t carry = bb[i - 2];
            for (size_t k = 0; k < L1; k++) {
                uint64_t v = (uint64_t)b1[k] + b0[k] + carry;
                b2[k] = (uint32_t)(v % 1000000000u);
                carry = v / 1000000000u;
            }
            uint64_t s2 = s1 + s0 + bb[i - 2];
            if (s2 > ((uint64_t)1 << 60)) s2 = ((uint64_t)1 << 60);
            if (s2 <= M) used[s2] = 1;
            while (used[cand]) cand++;
            bb[i] = (uint32_t)cand;
            used[cand] = 1;
            /* rotate */
            uint32_t *tmp = b0; b0 = b1; b1 = b2; b2 = tmp;
            s0 = s1; s1 = s2;
        }
        /* now b1 = a(i), b0 = a(i-1) */
        memset(X, 0, W * 4);
        memcpy(X + Fl, b1, L1 * 4);
        memset(Z, 0, W * 4);
        for (size_t l = 0; l <= Fl; l++) {
            uint64_t carry = 0;
            for (size_t m = 0; m < L1 && l + m < W; m++) {
                uint64_t v = (uint64_t)P[l] * b0[m] + Z[l + m] + carry;
                Z[l + m] = (uint32_t)(v % 1000000000u);
                carry = v / 1000000000u;
            }
            if (l + L1 < W) Z[l + L1] += (uint32_t)carry;
        }
        if (rs_cmp(X, Z, W) >= 0) rs_sub(X, Z, W);
        else { rs_sub(Z, X, W); memcpy(X, Z, W * 4); }

        memset(Q, 0, W * 4);
        memset(R, 0, L1 * 4);
        for (size_t l = W; l > 0; l--) {
            uint32_t limb = X[l - 1];
            for (int q = 8; q >= 0; q--) {
                uint32_t dg = (limb / p10[q]) % 10;
                rs_mul_add_small(R, L1, 10, dg);
                uint32_t cnt = 0;
                while (rs_cmp(R, b0, L1) >= 0) { rs_sub(R, b0, L1); cnt++; }
                rs_mul_add_small(Q, W, 10, cnt);
            }
        }
        uint64_t carry = 0;
        for (size_t k = 0; k < W; k++) {
            uint64_t v = (uint64_t)S[k] + Q[k] + carry;
            S[k] = (uint32_t)(v % 1000000000u);
            carry = v / 1000000000u;
        }
    }

    /* S = floor(sum * 10^F); digit k (0-based) is at LSD position F-k */
    size_t cnt = F + 1;
    uint8_t *out = (uint8_t *)malloc(cnt);
    for (size_t k = 0; k < cnt; k++) {
        size_t j = F - k;
        out[k] = (uint8_t)((S[j / 9] / p10[j % 9]) % 10);
    }
    free(rs_digits);
    rs_digits = out;
    rs_have = cnt - 25; /* trust all but guard digits */

    free(P); free(b0); free(b1); free(b2); free(X); free(Z); free(Q); free(S);
    free(R); free(used); free(bb);
}

seq_t a(idx_t n) {
    if (n == 0) return 0;
    if ((size_t)n > rs_have) {
        size_t m = rs_have * 2;
        if (m < (size_t)n) m = (size_t)n;
        if (m < 64) m = 64;
        rs_compute(m);
    }
    return (seq_t)rs_digits[n - 1];
}
