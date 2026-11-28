/*
 * A380795  Decimal expansion of the smallest acute vertex angles, in radians,
 *          in a pentakis dodecahedron face.
 * https://oeis.org/A380795
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, cons, easy
 * Formula:   a(n) = digit n+1 after the decimal point of arccos((5 - phi)/6)
 *            = pi/2 - arcsin((9 - sqrt(5))/12), phi = (1+sqrt(5))/2. The code
 *            evaluates arcsin(c) = c * sum_{k>=0} binom(2k,k)/(4^k (2k+1)) *
 *            x^k with x = c^2 = (86 - 18*sqrt(5))/144. Terms are kept as
 *            pairs P + Q*sqrt(5) in signed base-1e9 fixed...
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdint.h>

typedef long long a380795_i64;
#define A380795_B 1000000000LL

static a380795_i64 a380795_fl(a380795_i64 x) {
    return x >= 0 ? x / A380795_B : -((-x + A380795_B - 1) / A380795_B);
}

static void a380795_nrm(a380795_i64 *x, size_t L) {
    for (size_t i = 0; i + 1 < L; i++) {
        a380795_i64 c = a380795_fl(x[i]);
        x[i] -= c * A380795_B;
        x[i + 1] += c;
    }
}

/* floor division of normalized signed fixed-point number by small d */
static void a380795_dv(a380795_i64 *x, size_t L, a380795_i64 d) {
    a380795_i64 t = x[L - 1];
    a380795_i64 q = t >= 0 ? t / d : -((-t + d - 1) / d);
    a380795_i64 r = t - q * d;
    x[L - 1] = q;
    for (size_t i = L - 1; i-- > 0;) {
        a380795_i64 cur = r * A380795_B + x[i];
        a380795_i64 qq = cur / d;
        x[i] = qq;
        r = cur - qq * d;
    }
}

static void a380795_ml(a380795_i64 *x, size_t L, a380795_i64 m) {
    for (size_t i = 0; i < L; i++) x[i] *= m;
    a380795_nrm(x, L);
}

/* out = atan(1/q) fixed point */
static void a380795_atan_inv(a380795_i64 *out, size_t L, size_t F, a380795_i64 q, size_t K) {
    a380795_i64 *t = (a380795_i64 *)calloc(L, sizeof(a380795_i64));
    memset(out, 0, L * sizeof(a380795_i64));
    t[F] = 1;
    a380795_dv(t, L, q);
    for (size_t i = 0; i < L; i++) out[i] = t[i];
    a380795_i64 q2 = q * q;
    a380795_i64 *u = (a380795_i64 *)calloc(L, sizeof(a380795_i64));
    for (size_t k = 1; k <= K; k++) {
        a380795_dv(t, L, q2);
        memcpy(u, t, L * sizeof(a380795_i64));
        a380795_dv(u, L, (a380795_i64)(2 * k + 1));
        if (k & 1) for (size_t i = 0; i < L; i++) out[i] -= u[i];
        else for (size_t i = 0; i < L; i++) out[i] += u[i];
    }
    a380795_nrm(out, L);
    free(t); free(u);
}

static uint8_t *a380795_dig = NULL;
static size_t a380795_have = 0;

static void a380795_compute(size_t M) {
    size_t D = M + 20;
    size_t F = D / 9 + 3;
    size_t L = F + 2;
    size_t N9 = 9 * F;
    size_t i;
    a380795_i64 *P = (a380795_i64 *)calloc(L, sizeof(a380795_i64));
    a380795_i64 *Q = (a380795_i64 *)calloc(L, sizeof(a380795_i64));
    a380795_i64 *tP = (a380795_i64 *)calloc(L, sizeof(a380795_i64));
    a380795_i64 *tQ = (a380795_i64 *)calloc(L, sizeof(a380795_i64));
    a380795_i64 *SP = (a380795_i64 *)calloc(L, sizeof(a380795_i64));
    a380795_i64 *SQ = (a380795_i64 *)calloc(L, sizeof(a380795_i64));
    a380795_i64 *s5 = (a380795_i64 *)calloc(L, sizeof(a380795_i64));
    a380795_i64 *t = (a380795_i64 *)calloc(L, sizeof(a380795_i64));
    a380795_i64 *A = (a380795_i64 *)calloc(L, sizeof(a380795_i64));
    a380795_i64 *Bv = (a380795_i64 *)calloc(L, sizeof(a380795_i64));
    a380795_i64 *Bs = (a380795_i64 *)calloc(L, sizeof(a380795_i64));
    a380795_i64 *p5 = (a380795_i64 *)calloc(L, sizeof(a380795_i64));
    a380795_i64 *p239 = (a380795_i64 *)calloc(L, sizeof(a380795_i64));
    a380795_i64 *res = (a380795_i64 *)calloc(L, sizeof(a380795_i64));
    uint64_t *prod = (uint64_t *)calloc(2 * L, sizeof(uint64_t));

    /* sqrt(5) = (9/4) sqrt(1 - 1/81) */
    {
        size_t K2 = (size_t)(N9 / 1.9) + 10;
        a380795_i64 *R = s5;
        R[F] = 1;
        t[F] = 1;
        a380795_dv(t, L, 162);
        for (i = 0; i < L; i++) R[i] -= t[i];
        for (size_t k = 2; k <= K2; k++) {
            a380795_ml(t, L, (a380795_i64)(2 * k - 3));
            a380795_dv(t, L, (a380795_i64)(162 * k));
            for (i = 0; i < L; i++) R[i] -= t[i];
        }
        a380795_nrm(R, L);
        a380795_ml(R, L, 9);
        a380795_dv(R, L, 4);
    }

    /* arcsin series */
    {
        size_t K = (size_t)(N9 * 2.1) + 10;
        P[F] = 1;
        SP[F] = 1;
        for (size_t k = 1; k <= K; k++) {
            a380795_i64 m = (a380795_i64)(2 * k - 1);
            for (i = 0; i < L; i++) {
                a380795_i64 p = P[i], q = Q[i];
                P[i] = m * (86 * p - 90 * q);
                Q[i] = m * (86 * q - 18 * p);
            }
            a380795_nrm(P, L);
            a380795_nrm(Q, L);
            a380795_dv(P, L, (a380795_i64)(288 * k));
            a380795_dv(Q, L, (a380795_i64)(288 * k));
            memcpy(tP, P, L * sizeof(a380795_i64));
            memcpy(tQ, Q, L * sizeof(a380795_i64));
            a380795_dv(tP, L, (a380795_i64)(2 * k + 1));
            a380795_dv(tQ, L, (a380795_i64)(2 * k + 1));
            for (i = 0; i < L; i++) { SP[i] += tP[i]; SQ[i] += tQ[i]; }
        }
        a380795_nrm(SP, L);
        a380795_nrm(SQ, L);
    }

    /* multiply by c = (9 - sqrt5)/12: A + B sqrt5 */
    for (i = 0; i < L; i++) {
        A[i] = 9 * SP[i] - 5 * SQ[i];
        Bv[i] = 9 * SQ[i] - SP[i];
    }
    a380795_nrm(A, L); a380795_nrm(Bv, L);
    a380795_dv(A, L, 12); a380795_dv(Bv, L, 12);

    /* Bs = Bv * s5 */
    {
        int neg = Bv[L - 1] < 0;
        if (neg) { for (i = 0; i < L; i++) Bv[i] = -Bv[i]; a380795_nrm(Bv, L); }
        for (i = 0; i < L; i++) {
            if (Bv[i] == 0) continue;
            uint64_t carry = 0;
            for (size_t j = 0; j < L; j++) {
                uint64_t cur = prod[i + j] + (uint64_t)Bv[i] * (uint64_t)s5[j] + carry;
                prod[i + j] = cur % (uint64_t)A380795_B;
                carry = cur / (uint64_t)A380795_B;
            }
            prod[i + L] = carry;
        }
        for (i = 0; i < L; i++) Bs[i] = (a380795_i64)prod[i + F];
        if (neg) { for (i = 0; i < L; i++) Bs[i] = -Bs[i]; a380795_nrm(Bs, L); }
    }

    /* pi/2 = 8 atan(1/5) - 2 atan(1/239) */
    a380795_atan_inv(p5, L, F, 5, (size_t)(N9 / 1.39) + 5);
    a380795_atan_inv(p239, L, F, 239, (size_t)(N9 / 4.75) + 5);
    for (i = 0; i < L; i++) res[i] = 8 * p5[i] - 2 * p239[i] - A[i] - Bs[i];
    a380795_nrm(res, L);

    uint8_t *out = (uint8_t *)malloc(M);
    static const a380795_i64 pw[9] = {1, 10, 100, 1000, 10000, 100000, 1000000, 10000000, 100000000};
    for (size_t j = 1; j <= M; j++) {
        size_t idx = F - 1 - (j - 1) / 9;
        size_t pos = (j - 1) % 9;
        out[j - 1] = (uint8_t)((res[idx] / pw[8 - pos]) % 10);
    }

    free(P); free(Q); free(tP); free(tQ); free(SP); free(SQ); free(s5); free(t);
    free(A); free(Bv); free(Bs); free(p5); free(p239); free(res); free(prod);
    free(a380795_dig);
    a380795_dig = out;
    a380795_have = M;
}

seq_t a(idx_t n) {
    if ((size_t)n + 1 > a380795_have) {
        size_t M = a380795_have * 2;
        if (M < (size_t)n + 20) M = (size_t)n + 20;
        if (M < 64) M = 64;
        a380795_compute(M);
    }
    return (seq_t)a380795_dig[n];
}
