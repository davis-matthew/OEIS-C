/*
 * A296480  Decimal expansion of limiting power-ratio for A295951; see
 *          Comments.
 * https://oeis.org/A296480
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy, cons
 * Formula:   L = lim a(n)/phi^n for A295951 (a(n)=a(n-1)+a(n-2)+b(n), a(0)=2,
 *            a(1)=3, b(0)=1, b(1)=4, a and b complementary increasing),
 *            phi=(1+sqrt(5))/2; computed as a(N)/phi^N with exact big
 *            integers (phi^-N = |F(N)*phi - F(N+1)|); a(n) here = n-th
 *            decimal digit of L
 * Range:     u8 n <= 86, u16 n <= 86, u32 n <= 86, u64 n <= 86, u128 n <= 86,
 *            big any n
 * Validated: partial, pass, 86 terms through n = 86 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

#define LSB_BASE 1000000000u

static size_t lsb_len(const uint32_t *x, size_t L) {
    while (L > 0 && x[L - 1] == 0) L--;
    return L;
}

static void lsb_add(uint32_t *r, const uint32_t *a, const uint32_t *b, size_t L) {
    uint32_t c = 0;
    for (size_t i = 0; i < L; i++) {
        uint32_t s = a[i] + b[i] + c;
        if (s >= LSB_BASE) { s -= LSB_BASE; c = 1; } else c = 0;
        r[i] = s;
    }
}

static void lsb_add_small(uint32_t *x, size_t L, uint32_t v) {
    uint64_t c = v;
    for (size_t i = 0; i < L && c; i++) {
        uint64_t s = (uint64_t)x[i] + c;
        x[i] = (uint32_t)(s % LSB_BASE);
        c = s / LSB_BASE;
    }
}

/* r must be zeroed, length la+lb */
static void lsb_mul(uint32_t *r, const uint32_t *a, size_t la, const uint32_t *b, size_t lb) {
    for (size_t i = 0; i < la; i++) {
        uint64_t carry = 0;
        uint64_t ai = a[i];
        for (size_t j = 0; j < lb; j++) {
            uint64_t cur = (uint64_t)r[i + j] + ai * b[j] + carry;
            r[i + j] = (uint32_t)(cur % LSB_BASE);
            carry = cur / LSB_BASE;
        }
        r[i + lb] = (uint32_t)carry;
    }
}

static int lsb_cmp(const uint32_t *a, const uint32_t *b, size_t L) {
    for (size_t i = L; i > 0; i--) {
        if (a[i - 1] < b[i - 1]) return -1;
        if (a[i - 1] > b[i - 1]) return 1;
    }
    return 0;
}

static void lsb_sub(uint32_t *a, const uint32_t *b, size_t L) {
    int64_t borrow = 0;
    for (size_t i = 0; i < L; i++) {
        int64_t v = (int64_t)a[i] - (int64_t)b[i] - borrow;
        if (v < 0) { v += LSB_BASE; borrow = 1; } else borrow = 0;
        a[i] = (uint32_t)v;
    }
}

static void lsb_mul_small(uint32_t *x, size_t L, uint32_t m) {
    uint64_t carry = 0;
    for (size_t i = 0; i < L; i++) {
        uint64_t v = (uint64_t)x[i] * m + carry;
        x[i] = (uint32_t)(v % LSB_BASE);
        carry = v / LSB_BASE;
    }
}

/* first M decimal digits of golden ratio: 1,6,1,8,... */
static uint8_t *lsb_phi_digits(size_t M) {
    size_t L = M / 9 + 4;
    uint32_t *p = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *r = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *d = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *t = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint8_t *s = (uint8_t *)malloc(M);
    uint8_t *out = (uint8_t *)malloc(M);
    for (size_t i = 0; i < M; i++) {
        lsb_mul_small(r, L, 100);
        lsb_add_small(r, L, i == 0 ? 5 : 0);
        memcpy(d, p, L * sizeof(uint32_t));
        lsb_mul_small(d, L, 20);
        uint32_t lo = 0, hi = 9;
        while (lo < hi) {
            uint32_t mid = (lo + hi + 1) / 2;
            memcpy(t, d, L * sizeof(uint32_t));
            lsb_add_small(t, L, mid);
            lsb_mul_small(t, L, mid);
            if (lsb_cmp(t, r, L) <= 0) lo = mid; else hi = mid - 1;
        }
        memcpy(t, d, L * sizeof(uint32_t));
        lsb_add_small(t, L, lo);
        lsb_mul_small(t, L, lo);
        lsb_sub(r, t, L);
        lsb_mul_small(p, L, 10);
        lsb_add_small(p, L, lo);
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
    return out;
}

static char *lsb_str = NULL;
static size_t lsb_validP = 0;

static void lsb_compute(size_t P) {
    size_t N = 5 * (P + 10) + 50;
    size_t LA = N / 36 + 6;
    size_t M = P + (N * 42) / 100 + 20;
    size_t S = M - 1;
    size_t LP = M / 9 + 3;

    /* b sequence (small values) */
    uint32_t *b = (uint32_t *)malloc((N + 1) * sizeof(uint32_t));
    uint64_t sa[128];
    size_t ns = 2;
    bool active = true;
    sa[0] = 2; sa[1] = 3;
    b[0] = 1; b[1] = 4;
    uint64_t next = 5;
    for (size_t k = 2; k <= N; k++) {
        uint64_t cand = next;
        for (;;) {
            bool found = false;
            for (size_t i = 0; i < ns; i++) if (sa[i] == cand) { found = true; break; }
            if (!found) break;
            cand++;
        }
        b[k] = (uint32_t)cand;
        next = cand + 1;
        if (active) {
            uint64_t v = sa[ns - 1] + sa[ns - 2] + cand;
            sa[ns++] = v;
            if (v >= (1ULL << 60) || ns >= 126) active = false;
        }
    }

    /* big a(N) */
    uint32_t *p2 = (uint32_t *)calloc(LA, sizeof(uint32_t));
    uint32_t *p1 = (uint32_t *)calloc(LA, sizeof(uint32_t));
    p2[0] = 2; p1[0] = 3;
    for (size_t k = 2; k <= N; k++) {
        lsb_add(p2, p1, p2, LA);
        lsb_add_small(p2, LA, b[k]);
        uint32_t *t = p1; p1 = p2; p2 = t;
    }
    uint32_t *aN = p1;
    free(p2);

    /* Fibonacci F(N), F(N+1) */
    uint32_t *f0 = (uint32_t *)calloc(LA, sizeof(uint32_t));
    uint32_t *f1 = (uint32_t *)calloc(LA, sizeof(uint32_t));
    f1[0] = 1;
    for (size_t k = 0; k < N; k++) {
        lsb_add(f0, f0, f1, LA);
        uint32_t *t = f0; f0 = f1; f1 = t;
    }
    /* f0 = F(N), f1 = F(N+1) */

    /* Phi = floor(phi * 10^S) */
    uint8_t *dg = lsb_phi_digits(M);
    uint32_t *Phi = (uint32_t *)calloc(LP, sizeof(uint32_t));
    uint32_t pw[9];
    pw[0] = 1;
    for (int i = 1; i < 9; i++) pw[i] = pw[i - 1] * 10;
    for (size_t j = 0; j < M; j++) {
        size_t pos = M - 1 - j;
        Phi[pos / 9] += (uint32_t)dg[j] * pw[pos % 9];
    }
    free(dg);

    size_t LX = LA + LP + 2;
    uint32_t *X = (uint32_t *)calloc(LX, sizeof(uint32_t));
    uint32_t *Y = (uint32_t *)calloc(LX, sizeof(uint32_t));
    size_t lf0 = lsb_len(f0, LA), lPhi = lsb_len(Phi, LP);
    lsb_mul(X, f0, lf0, Phi, lPhi);

    size_t LT = S / 9 + 1;
    uint32_t *tp = (uint32_t *)calloc(LT, sizeof(uint32_t));
    tp[S / 9] = pw[S % 9];
    size_t lf1 = lsb_len(f1, LA);
    lsb_mul(Y, f1, lf1, tp, LT);
    free(tp);

    if (lsb_cmp(X, Y, LX) >= 0) lsb_sub(X, Y, LX);
    else { lsb_sub(Y, X, LX); memcpy(X, Y, LX * sizeof(uint32_t)); }
    free(Y);

    size_t la = lsb_len(aN, LA), lt = lsb_len(X, LX);
    uint32_t *R = (uint32_t *)calloc(la + lt + 2, sizeof(uint32_t));
    lsb_mul(R, aN, la, X, lt);
    size_t lr = lsb_len(R, la + lt + 2);

    char *str = (char *)malloc(lr * 9 + 4);
    size_t pos = 0;
    pos += (size_t)sprintf(str + pos, "%u", (unsigned)R[lr - 1]);
    for (size_t i = lr - 1; i > 0; i--)
        pos += (size_t)sprintf(str + pos, "%09u", (unsigned)R[i - 1]);

    free(b); free(aN); free(f0); free(f1); free(Phi); free(X); free(R);
    free(lsb_str);
    lsb_str = str;
    lsb_validP = P;
}

seq_t a(idx_t n) {
    if (n == 0) return 0;
    if ((size_t)n + 30 > lsb_validP) {
        size_t P = lsb_validP * 2;
        if (P < (size_t)n + 30) P = (size_t)n + 30;
        if (P < 100) P = 100;
        lsb_compute(P);
    }
    return (seq_t)(lsb_str[n - 1] - '0');
}
