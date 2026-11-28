/*
 * A296428  Decimal expansion of ratio-sum for A295367; see Comments.
 * https://oeis.org/A296428
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy, cons
 * Formula:   a(n) = n-th digit of S = Sum_{k>=1} |A295367(k)/A295367(k-1) -
 *            phi|, phi=(1+sqrt(5))/2; with e(1)=2-phi, e(k)=b(k-1)*b(k-2) -
 *            e(k-1)/phi, term_k = e(k)/A295367(k-1), computed in big fixed
 *            point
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
#include <stdbool.h>

#define RS_B 1000000000u

static int rs_cmp(const uint32_t *x, const uint32_t *y, size_t L) {
    for (size_t i = L; i > 0; i--) {
        if (x[i - 1] < y[i - 1]) return -1;
        if (x[i - 1] > y[i - 1]) return 1;
    }
    return 0;
}

static void rs_sub(uint32_t *x, const uint32_t *y, size_t L) {
    int64_t borrow = 0;
    for (size_t i = 0; i < L; i++) {
        int64_t v = (int64_t)x[i] - (int64_t)y[i] - borrow;
        if (v < 0) { v += RS_B; borrow = 1; } else borrow = 0;
        x[i] = (uint32_t)v;
    }
}

static void rs_add(uint32_t *x, const uint32_t *y, size_t L) {
    uint32_t carry = 0;
    for (size_t i = 0; i < L; i++) {
        uint32_t v = x[i] + y[i] + carry;
        if (v >= RS_B) { v -= RS_B; carry = 1; } else carry = 0;
        x[i] = v;
    }
}

static void rs_halve(uint32_t *x, size_t L) {
    uint64_t rem = 0;
    for (size_t i = L; i > 0; i--) {
        uint64_t v = rem * RS_B + x[i - 1];
        x[i - 1] = (uint32_t)(v / 2);
        rem = v % 2;
    }
}

/* quo[0..ln-1] = floor(num / den) */
static void rs_div(const uint32_t *num, size_t ln, const uint32_t *den, size_t ld, uint32_t *quo) {
    size_t dl = ld;
    while (dl > 0 && den[dl - 1] == 0) dl--;
    size_t n1 = dl + 1;
    uint32_t *R = (uint32_t *)calloc(dl + 2, sizeof(uint32_t));
    uint32_t *t = (uint32_t *)calloc(dl + 2, sizeof(uint32_t));
    uint32_t *dp = (uint32_t *)calloc(dl + 2, sizeof(uint32_t));
    memcpy(dp, den, dl * sizeof(uint32_t));
    for (size_t i = ln; i-- > 0;) {
        for (size_t j = dl; j > 0; j--) R[j] = R[j - 1];
        R[0] = num[i];
        double rr = (double)R[dl] * 1e18 + (double)R[dl - 1] * 1e9 + (dl >= 2 ? (double)R[dl - 2] : 0.0);
        double dd = (double)den[dl - 1] * 1e9 + (dl >= 2 ? (double)den[dl - 2] : 0.0);
        double q = rr / dd;
        if (q >= 999999999.0) q = 999999999.0;
        if (q < 0) q = 0;
        uint64_t qq = (uint64_t)q;
        uint64_t carry = 0;
        for (size_t j = 0; j < n1; j++) {
            uint64_t v = (uint64_t)dp[j] * qq + carry;
            t[j] = (uint32_t)(v % RS_B);
            carry = v / RS_B;
        }
        while (rs_cmp(t, R, n1) > 0) { qq--; rs_sub(t, dp, n1); }
        rs_sub(R, t, n1);
        while (rs_cmp(R, dp, n1) >= 0) { rs_sub(R, dp, n1); qq++; }
        quo[i] = (uint32_t)qq;
    }
    free(R); free(t); free(dp);
}

static size_t rs_len(const uint32_t *x, size_t L) {
    while (L > 0 && x[L - 1] == 0) L--;
    return L;
}

static uint8_t *rs_digits = NULL;
static size_t rs_have = 0;

static void rs_compute(size_t D) {
    size_t F = D / 9 + 4;
    size_t NL = F + 2;
    size_t La = NL + 4;

    /* sqrt(5) fixed point via integer Newton */
    uint32_t *N = (uint32_t *)calloc(2 * F + 1, sizeof(uint32_t));
    uint32_t *x = (uint32_t *)calloc(F + 1, sizeof(uint32_t));
    uint32_t *q = (uint32_t *)calloc(2 * F + 1, sizeof(uint32_t));
    N[2 * F] = 5;
    x[F] = 3;
    for (;;) {
        memset(q, 0, (2 * F + 1) * sizeof(uint32_t));
        rs_div(N, 2 * F + 1, x, F + 1, q);
        uint32_t *y = (uint32_t *)calloc(F + 1, sizeof(uint32_t));
        memcpy(y, x, (F + 1) * sizeof(uint32_t));
        rs_add(y, q, F + 1);
        rs_halve(y, F + 1);
        if (rs_cmp(y, x, F + 1) >= 0) { free(y); break; }
        memcpy(x, y, (F + 1) * sizeof(uint32_t));
        free(y);
    }
    x[F] += 1;
    rs_halve(x, F + 1);   /* phi */
    uint32_t *ph = (uint32_t *)calloc(NL, sizeof(uint32_t));
    uint32_t *iph = (uint32_t *)calloc(NL, sizeof(uint32_t));
    memcpy(ph, x, (F + 1) * sizeof(uint32_t));
    memcpy(iph, x, (F + 1) * sizeof(uint32_t));
    iph[F] -= 1;
    free(N); free(x); free(q);

    uint32_t *S = (uint32_t *)calloc(NL, sizeof(uint32_t));
    uint32_t *E = (uint32_t *)calloc(NL, sizeof(uint32_t));
    uint32_t *P = (uint32_t *)calloc(NL, sizeof(uint32_t));
    uint32_t *quo = (uint32_t *)calloc(NL, sizeof(uint32_t));
    uint32_t *prod = (uint32_t *)calloc(2 * NL, sizeof(uint32_t));
    uint32_t *am2 = (uint32_t *)calloc(La, sizeof(uint32_t));
    uint32_t *am1 = (uint32_t *)calloc(La, sizeof(uint32_t));
    uint32_t *an = (uint32_t *)calloc(La, sizeof(uint32_t));

    /* e1 = 2 - phi */
    E[F] = 2;
    rs_sub(E, ph, NL);
    am2[0] = 1;
    am1[0] = 2;

    /* term 1: e1 / a(0) */
    memset(quo, 0, NL * sizeof(uint32_t));
    rs_div(E, NL, am2, La, quo);
    rs_add(S, quo, NL);

    uint64_t asmall[128];
    size_t acnt = 2;
    asmall[0] = 1; asmall[1] = 2;
    uint64_t cand = 5, b_prev = 4, b_pp = 3;

    for (;;) {
        if (rs_len(am1, La) > NL) break;
        uint64_t p = b_prev * b_pp;
        /* e = p*B^F - e*invphi */
        memset(prod, 0, 2 * NL * sizeof(uint32_t));
        for (size_t i = 0; i < NL; i++) {
            if (E[i] == 0) continue;
            uint64_t carry = 0;
            for (size_t j = 0; j < NL; j++) {
                uint64_t v = (uint64_t)prod[i + j] + (uint64_t)E[i] * iph[j] + carry;
                prod[i + j] = (uint32_t)(v % RS_B);
                carry = v / RS_B;
            }
            prod[i + NL] += (uint32_t)carry;
        }
        memset(P, 0, NL * sizeof(uint32_t));
        P[F] = (uint32_t)(p % RS_B);
        P[F + 1] = (uint32_t)(p / RS_B);
        rs_sub(P, prod + F, NL);
        memcpy(E, P, NL * sizeof(uint32_t));

        memset(quo, 0, NL * sizeof(uint32_t));
        rs_div(E, NL, am1, La, quo);
        rs_add(S, quo, NL);

        /* a(k) = a(k-1) + a(k-2) + p */
        memcpy(an, am1, La * sizeof(uint32_t));
        rs_add(an, am2, La);
        uint64_t carry = p;
        for (size_t i = 0; i < La && carry; i++) {
            uint64_t s = (uint64_t)an[i] + carry;
            an[i] = (uint32_t)(s % RS_B);
            carry = s / RS_B;
        }
        if (rs_len(an, La) <= 2 && acnt < 128) {
            asmall[acnt++] = (uint64_t)an[1] * RS_B + an[0];
        }
        uint32_t *tmp = am2; am2 = am1; am1 = an; an = tmp;

        for (;;) {
            bool used = false;
            for (size_t i = 0; i < acnt; i++) if (asmall[i] == cand) { used = true; break; }
            if (!used) break;
            cand++;
        }
        b_pp = b_prev;
        b_prev = cand;
        cand++;
    }

    size_t M = 1 + 9 * F;
    uint8_t *out = (uint8_t *)malloc(M);
    out[0] = (uint8_t)(S[F] % 10);
    size_t pos = 1;
    for (size_t i = F; i > 0; i--) {
        uint32_t v = S[i - 1];
        uint8_t dg[9];
        for (int j = 8; j >= 0; j--) { dg[j] = (uint8_t)(v % 10); v /= 10; }
        for (int j = 0; j < 9; j++) out[pos++] = dg[j];
    }

    free(ph); free(iph); free(S); free(E); free(P); free(quo); free(prod);
    free(am2); free(am1); free(an);
    free(rs_digits);
    rs_digits = out;
    rs_have = M - 20;
}

seq_t a(idx_t n) {
    if (n == 0) return 0;
    if ((size_t)n > rs_have) {
        size_t D = rs_have * 2;
        if (D < (size_t)n + 20) D = (size_t)n + 20;
        if (D < 64) D = 64;
        rs_compute(D);
    }
    return (seq_t)rs_digits[n - 1];
}
