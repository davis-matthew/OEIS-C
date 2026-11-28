/*
 * A256831  Decimal expansion of Pell factorial constant.
 * https://oeis.org/A256831
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, cons
 * Formula:   a(n) = floor(10^(n-1) * C) mod 10, where C = Product_{k>=1} (1 -
 *            q^k) = Sum_{m in Z} (-1)^m q^(m(3m-1)/2), q =
 *            (1-sqrt(2))/(1+sqrt(2)) = -(3-2*sqrt(2)); computed exactly as
 *            integers A-B*sqrt(2) plus a Newton sqrt(2)
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef uint32_t A256831_limb;

static void A256831_mulv(A256831_limb *r, const A256831_limb *a, size_t la,
                         const A256831_limb *b, size_t lb) {
    memset(r, 0, (la + lb) * sizeof(A256831_limb));
    for (size_t i = 0; i < la; i++) {
        if (a[i] == 0) continue;
        uint64_t carry = 0;
        uint64_t ai = a[i];
        for (size_t j = 0; j < lb; j++) {
            uint64_t t = ai * b[j] + r[i + j] + carry;
            r[i + j] = (A256831_limb)t;
            carry = t >> 32;
        }
        r[i + lb] = (A256831_limb)carry;
    }
}

/* one Newton step y <- y*(3/2 - y^2) for y ~ 1/sqrt(2), p fractional limbs */
static void A256831_newton(A256831_limb *Y, size_t p) {
    A256831_limb *Y2 = (A256831_limb *)malloc(2 * p * sizeof(A256831_limb));
    A256831_limb *W = (A256831_limb *)calloc(2 * p + 1, sizeof(A256831_limb));
    A256831_limb *Z = (A256831_limb *)malloc((3 * p + 1) * sizeof(A256831_limb));
    A256831_mulv(Y2, Y, p, Y, p);
    /* W = 1.5 * 2^(64p) - Y2 */
    A256831_limb *T = (A256831_limb *)calloc(2 * p + 1, sizeof(A256831_limb));
    T[2 * p] = 1;
    T[2 * p - 1] = 0x80000000u;
    int64_t borrow = 0;
    for (size_t i = 0; i < 2 * p + 1; i++) {
        int64_t d = (int64_t)T[i] - (i < 2 * p ? (int64_t)Y2[i] : 0) - borrow;
        if (d < 0) { d += ((int64_t)1 << 32); borrow = 1; } else borrow = 0;
        W[i] = (A256831_limb)d;
    }
    A256831_mulv(Z, Y, p, W, 2 * p + 1);
    for (size_t i = 0; i < p; i++) Y[i] = Z[2 * p + i];
    free(Y2); free(W); free(Z); free(T);
}

/* returns sqrt(2) * 2^(32P) in P+1 limbs */
static A256831_limb *A256831_sqrt2(size_t P) {
    size_t lv[64];
    int nl = 0;
    size_t p = P;
    while (p > 6) { lv[nl++] = p; p = p / 2 + 2; }
    size_t base = p;
    A256831_limb *Y = (A256831_limb *)calloc(base, sizeof(A256831_limb));
    double y = 0.70710678118654752440;
    double sc = y * 4294967296.0;
    A256831_limb hi = (A256831_limb)sc;
    double rem = sc - (double)hi;
    A256831_limb lo = (A256831_limb)(rem * 4294967296.0);
    Y[base - 1] = hi;
    Y[base - 2] = lo;
    for (int it = 0; it < 3; it++) A256831_newton(Y, base);
    size_t pold = base;
    for (int k = nl - 1; k >= 0; k--) {
        size_t pn = lv[k];
        A256831_limb *Yn = (A256831_limb *)calloc(pn, sizeof(A256831_limb));
        for (size_t i = 0; i < pold; i++) Yn[i + (pn - pold)] = Y[i];
        free(Y);
        Y = Yn;
        pold = pn;
        A256831_newton(Y, pn);
    }
    A256831_limb *S = (A256831_limb *)calloc(P + 1, sizeof(A256831_limb));
    for (size_t i = 0; i < P; i++) {
        S[i] |= (Y[i] << 1);
        S[i + 1] |= (Y[i] >> 31);
    }
    free(Y);
    return S;
}

static void A256831_addv(A256831_limb *d, const A256831_limb *s, size_t n, size_t lim) {
    uint64_t carry = 0;
    size_t i = 0;
    for (; i < n; i++) {
        uint64_t t = (uint64_t)d[i] + s[i] + carry;
        d[i] = (A256831_limb)t;
        carry = t >> 32;
    }
    while (carry && i < lim) {
        uint64_t t = (uint64_t)d[i] + carry;
        d[i] = (A256831_limb)t;
        carry = t >> 32;
        i++;
    }
}

static int A256831_cmp(const A256831_limb *a, const A256831_limb *b, size_t n) {
    for (size_t i = n; i-- > 0;) {
        if (a[i] != b[i]) return a[i] > b[i] ? 1 : -1;
    }
    return 0;
}

static void A256831_subv(A256831_limb *r, const A256831_limb *a, const A256831_limb *b, size_t n) {
    int64_t borrow = 0;
    for (size_t i = 0; i < n; i++) {
        int64_t d = (int64_t)a[i] - (int64_t)b[i] - borrow;
        if (d < 0) { d += ((int64_t)1 << 32); borrow = 1; } else borrow = 0;
        r[i] = (A256831_limb)d;
    }
}

static size_t A256831_trim(const A256831_limb *a, size_t n) {
    while (n > 0 && a[n - 1] == 0) n--;
    return n;
}

static unsigned char *A256831_gen(size_t Nd) {
    size_t N = Nd + 30;
    size_t emax = (N + 20) * 131 / 100 + 4;
    size_t Lm = emax * 255 / 3200 + 8;
    size_t Pf = Lm + N / 9 + 6;
    size_t P2 = Pf + 2;

    A256831_limb *A = (A256831_limb *)calloc(Lm, sizeof(A256831_limb));
    A256831_limb *B = (A256831_limb *)calloc(Lm, sizeof(A256831_limb));
    A256831_limb *PA = (A256831_limb *)calloc(Lm, sizeof(A256831_limb));
    A256831_limb *NA = (A256831_limb *)calloc(Lm, sizeof(A256831_limb));
    A256831_limb *PB = (A256831_limb *)calloc(Lm, sizeof(A256831_limb));
    A256831_limb *NB = (A256831_limb *)calloc(Lm, sizeof(A256831_limb));
    A[0] = 1;
    size_t len = 1;

    long long m = 0, nextE = 0;
    int phase = 1, sm = 1;
    for (size_t e = 0; e <= emax; e++) {
        if ((long long)e == nextE) {
            int s = sm * ((e & 1) ? -1 : 1);
            size_t n = len + 1 < Lm ? len + 1 : Lm;
            if (s > 0) { A256831_addv(PA, A, n, Lm); A256831_addv(PB, B, n, Lm); }
            else       { A256831_addv(NA, A, n, Lm); A256831_addv(NB, B, n, Lm); }
            if (phase == 0) {
                phase = 1;
                nextE = m * (3 * m + 1) / 2;
            } else {
                m++;
                phase = 0;
                nextE = m * (3 * m - 1) / 2;
                sm = (m & 1) ? -1 : 1;
            }
        }
        if (e < emax) {
            uint64_t ca = 0, cb = 0;
            size_t lim = len + 1 < Lm ? len + 1 : Lm;
            for (size_t i = 0; i < lim; i++) {
                uint64_t a = A[i], b = B[i];
                uint64_t ta = 3 * a + 4 * b + ca;
                uint64_t tb = 2 * a + 3 * b + cb;
                A[i] = (A256831_limb)ta; ca = ta >> 32;
                B[i] = (A256831_limb)tb; cb = tb >> 32;
            }
            if (len < Lm && (A[len] != 0 || B[len] != 0)) len++;
        }
    }

    /* SA = PA - NA, SB = PB - NB as sign/magnitude */
    A256831_limb *SA = (A256831_limb *)calloc(Lm, sizeof(A256831_limb));
    A256831_limb *SB = (A256831_limb *)calloc(Lm, sizeof(A256831_limb));
    int negA = 0;
    if (A256831_cmp(PA, NA, Lm) >= 0) A256831_subv(SA, PA, NA, Lm);
    else { A256831_subv(SA, NA, PA, Lm); negA = 1; }
    if (A256831_cmp(PB, NB, Lm) >= 0) A256831_subv(SB, PB, NB, Lm);
    else A256831_subv(SB, NB, PB, Lm);
    size_t lsa = A256831_trim(SA, Lm);
    size_t lsb = A256831_trim(SB, Lm);

    A256831_limb *S2full = A256831_sqrt2(P2);
    A256831_limb *S2 = S2full + 2; /* Pf+1 limbs, scale 2^(32 Pf) */

    size_t W = (lsa + Pf > lsb + Pf + 1 ? lsa + Pf : lsb + Pf + 1) + 2;
    A256831_limb *Xa = (A256831_limb *)calloc(W, sizeof(A256831_limb));
    A256831_limb *Xb = (A256831_limb *)calloc(W, sizeof(A256831_limb));
    A256831_limb *X = (A256831_limb *)calloc(W, sizeof(A256831_limb));
    for (size_t i = 0; i < lsa; i++) Xa[Pf + i] = SA[i];
    if (lsb > 0) {
        A256831_limb *Q = (A256831_limb *)malloc((lsb + Pf + 1) * sizeof(A256831_limb));
        A256831_mulv(Q, SB, lsb, S2, Pf + 1);
        for (size_t i = 0; i < lsb + Pf + 1; i++) Xb[i] = Q[i];
        free(Q);
    }
    if (!negA) A256831_subv(X, Xa, Xb, W);
    else A256831_subv(X, Xb, Xa, W);

    unsigned char *dig = (unsigned char *)calloc(Nd + 16, 1);
    dig[0] = (unsigned char)X[Pf];

    size_t K = (N * 3322 / 1000 + 64) / 32 + 2;
    if (K > Pf) K = Pf;
    A256831_limb *fr = (A256831_limb *)malloc(K * sizeof(A256831_limb));
    for (size_t j = 0; j < K; j++) fr[j] = X[Pf - K + j];
    size_t pos = 1;
    while (pos < Nd) {
        uint64_t carry = 0;
        for (size_t j = 0; j < K; j++) {
            uint64_t t = (uint64_t)fr[j] * 1000000000u + carry;
            fr[j] = (A256831_limb)t;
            carry = t >> 32;
        }
        unsigned c = (unsigned)carry;
        for (int d = 8; d >= 0; d--) {
            if (pos + (size_t)d < Nd + 16) dig[pos + d] = (unsigned char)(c % 10);
            c /= 10;
        }
        pos += 9;
    }

    free(fr); free(X); free(Xa); free(Xb); free(S2full);
    free(SA); free(SB);
    free(A); free(B); free(PA); free(NA); free(PB); free(NB);
    return dig;
}

seq_t a(idx_t n) {
    static unsigned char *dig = 0;
    static size_t cap = 0;
    size_t nn = (size_t)n;
    if (nn < 1) nn = 1;
    if (dig == 0 || nn > cap) {
        size_t nc = cap * 2;
        if (nc < 256) nc = 256;
        if (nc < nn + 16) nc = nn + 16;
        unsigned char *nd = A256831_gen(nc);
        if (dig) free(dig);
        dig = nd;
        cap = nc;
    }
    return (seq_t)dig[nn - 1];
}
