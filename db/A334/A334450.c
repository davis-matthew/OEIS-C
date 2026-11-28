/*
 * A334450  Decimal expansion of Product_{k>=1} (1 - 1/A002144(k)^5).
 * https://oeis.org/A334450
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, cons
 * Formula:   A334450 = Product_{p prime, p==1 (mod 4)} (1 - 1/p^5). Let P(s)
 *            = Product_{p==1 mod 4} (1 - p^-s) and Q(s) = P(2s)/P(s)^2 =
 *            Product (1+p^-s)/(1-p^-s) = beta(s)*zeta(s)/((1+2^-s)*zeta(2s)).
 *            Then P(s) = sqrt(P(2s)/Q(s)), P(5*2^K) ~ 1. Computed with
 *            fixed-point bignums, with zeta and beta by Borwein...
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 106 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

typedef uint32_t bq_u32;
typedef uint64_t bq_u64;

static int bq_G, bq_F, bq_NT;
static unsigned char *bq_dig = NULL;
static idx_t bq_have = 0;

static bq_u32 *bq_nb(int len) { return (bq_u32 *)calloc((size_t)len, sizeof(bq_u32)); }
static void bq_copy(bq_u32 *r, const bq_u32 *a) { for (int i = 0; i < bq_G; i++) r[i] = a[i]; }
static int bq_isz(const bq_u32 *a) { for (int i = 0; i < bq_G; i++) if (a[i]) return 0; return 1; }
static int bq_cmp(const bq_u32 *a, const bq_u32 *b) {
    for (int i = bq_G - 1; i >= 0; i--) if (a[i] != b[i]) return a[i] > b[i] ? 1 : -1;
    return 0;
}
static void bq_add(bq_u32 *r, const bq_u32 *a, const bq_u32 *b) {
    bq_u64 c = 0;
    for (int i = 0; i < bq_G; i++) { c += (bq_u64)a[i] + b[i]; r[i] = (bq_u32)c; c >>= 32; }
}
static void bq_sub(bq_u32 *r, const bq_u32 *a, const bq_u32 *b) {
    bq_u64 br = 0;
    for (int i = 0; i < bq_G; i++) {
        bq_u64 x = (bq_u64)a[i] - b[i] - br;
        r[i] = (bq_u32)x; br = (x >> 63) & 1;
    }
}
static void bq_mul_small(bq_u32 *a, bq_u32 m) {
    bq_u64 c = 0;
    for (int i = 0; i < bq_G; i++) { c += (bq_u64)a[i] * m; a[i] = (bq_u32)c; c >>= 32; }
}
static void bq_div_small(bq_u32 *a, bq_u32 m) {
    bq_u64 r = 0;
    for (int i = bq_G - 1; i >= 0; i--) {
        bq_u64 cur = (r << 32) | a[i];
        a[i] = (bq_u32)(cur / m); r = cur % m;
    }
}
static void bq_mul_low(bq_u32 *r, const bq_u32 *a, const bq_u32 *b) {
    bq_u32 *t = bq_nb(bq_G);
    for (int i = 0; i < bq_G; i++) {
        if (!a[i]) continue;
        bq_u64 c = 0;
        for (int j = 0; i + j < bq_G; j++) {
            c += (bq_u64)t[i + j] + (bq_u64)a[i] * b[j];
            t[i + j] = (bq_u32)c; c >>= 32;
        }
    }
    bq_copy(r, t); free(t);
}
static void bq_mul_fix(bq_u32 *r, const bq_u32 *a, const bq_u32 *b) {
    bq_u32 *t = bq_nb(2 * bq_G + 1);
    for (int i = 0; i < bq_G; i++) {
        if (!a[i]) continue;
        bq_u64 c = 0;
        for (int j = 0; j < bq_G; j++) {
            c += (bq_u64)t[i + j] + (bq_u64)a[i] * b[j];
            t[i + j] = (bq_u32)c; c >>= 32;
        }
        t[i + bq_G] = (bq_u32)c;
    }
    for (int i = 0; i < bq_G; i++) r[i] = t[bq_F + i];
    free(t);
}
static void bq_div_wide(const bq_u32 *num, int nl, const bq_u32 *D, bq_u32 *Q) {
    bq_u32 *rem = bq_nb(bq_G + 1);
    for (int i = nl * 32 - 1; i >= 0; i--) {
        bq_u32 c = (num[i >> 5] >> (i & 31)) & 1u;
        for (int j = 0; j <= bq_G; j++) {
            bq_u32 nc = rem[j] >> 31;
            rem[j] = (rem[j] << 1) | c; c = nc;
        }
        int ge = 1;
        if (!rem[bq_G]) {
            for (int j = bq_G - 1; j >= 0; j--)
                if (rem[j] != D[j]) { ge = rem[j] > D[j]; break; }
        }
        if (ge) {
            bq_u64 br = 0;
            for (int j = 0; j < bq_G; j++) {
                bq_u64 x = (bq_u64)rem[j] - D[j] - br;
                rem[j] = (bq_u32)x; br = (x >> 63) & 1;
            }
            rem[bq_G] -= (bq_u32)br;
            Q[i >> 5] |= 1u << (i & 31);
        }
    }
    free(rem);
}
static void bq_div_fix(bq_u32 *r, const bq_u32 *a, const bq_u32 *b) {
    int nl = bq_G + bq_F;
    bq_u32 *num = bq_nb(nl), *Q = bq_nb(nl);
    for (int i = 0; i < bq_G; i++) num[bq_F + i] = a[i];
    bq_div_wide(num, nl, b, Q);
    for (int i = 0; i < bq_G; i++) r[i] = Q[i];
    free(num); free(Q);
}
static void bq_div_int(bq_u32 *r, const bq_u32 *X, const bq_u32 *D) {
    bq_u32 *Q = bq_nb(bq_G);
    bq_div_wide(X, bq_G, D, Q);
    bq_copy(r, Q); free(Q);
}
static void bq_pow2neg(bq_u32 *r, long e) {
    for (int i = 0; i < bq_G; i++) r[i] = 0;
    if (e <= 32L * bq_F) {
        long idx = 32L * bq_F - e;
        r[idx >> 5] |= 1u << (idx & 31);
    }
}

/* sum_{k>=0} (-1)^k / m_k^s, m_k = k+1 (odd=0) or 2k+1 (odd=1); Borwein acceleration */
static void bq_series(bq_u32 *res, long s, int odd) {
    int n = bq_NT, F = bq_F;
    bq_u32 *a = bq_nb(bq_G), *A = bq_nb(bq_G), *P2 = bq_nb(bq_G), *N2 = bq_nb(bq_G);
    bq_u32 *t = bq_nb(bq_G), *d = bq_nb(bq_G), *tmp = bq_nb(bq_G);
    t[0] = 1;
    int alive = 1;
    for (int k = 0; k < n; k++) {
        bq_add(d, d, t);
        if (alive) {
            bq_u32 m = odd ? (bq_u32)(2 * k + 1) : (bq_u32)(k + 1);
            for (int i = 0; i < bq_G; i++) a[i] = 0;
            a[F] = 1;
            int dead = 0;
            if (m > 1) {
                for (long i = 0; i < s; i++) {
                    bq_div_small(a, m);
                    if (bq_isz(a)) { dead = 1; break; }
                }
            }
            if (dead) alive = 0;
            else {
                bq_mul_low(tmp, d, a);
                if (k & 1) { bq_sub(A, A, a); bq_add(N2, N2, tmp); }
                else { bq_add(A, A, a); bq_add(P2, P2, tmp); }
            }
        }
        bq_mul_small(t, 4u * (bq_u32)(n + k) * (bq_u32)(n - k));
        bq_div_small(t, (bq_u32)(2 * k + 1) * (bq_u32)(2 * k + 2));
    }
    bq_add(d, d, t);
    if (bq_cmp(P2, N2) >= 0) {
        bq_sub(P2, P2, N2); bq_div_int(tmp, P2, d); bq_sub(res, A, tmp);
    } else {
        bq_sub(N2, N2, P2); bq_div_int(tmp, N2, d); bq_add(res, A, tmp);
    }
    free(a); free(A); free(P2); free(N2); free(t); free(d); free(tmp);
}

static void bq_sqrt(bq_u32 *r, const bq_u32 *x, const bq_u32 *one) {
    bq_u32 *y = bq_nb(bq_G), *q = bq_nb(bq_G), *y2 = bq_nb(bq_G), *df = bq_nb(bq_G);
    bq_copy(y, one);
    for (int it = 0; it < 100; it++) {
        bq_div_fix(q, x, y);
        bq_add(y2, y, q);
        for (int i = bq_G - 1; i > 0; i--) { y2[i - 1] |= (y2[i] & 1u) << 31; }
        /* proper shift right by 1 */
        {
            bq_u32 carry = 0;
            bq_add(y2, y, q);
            for (int i = bq_G - 1; i >= 0; i--) {
                bq_u32 nc = y2[i] & 1u;
                y2[i] = (y2[i] >> 1) | (carry << 31);
                carry = nc;
            }
        }
        if (bq_cmp(y2, y) >= 0) bq_sub(df, y2, y); else bq_sub(df, y, y2);
        int small = df[0] <= 4;
        for (int i = 1; i < bq_G && small; i++) if (df[i]) small = 0;
        bq_copy(y, y2);
        if (small) break;
    }
    bq_copy(r, y);
    free(y); free(q); free(y2); free(df);
}

static void bq_gen(idx_t need) {
    int ndig = need < 200 ? 200 : (int)(need + need / 2);
    int Dd = ndig + 25;
    bq_F = (int)(Dd * 3.3219280949 / 32.0) + 4;
    bq_NT = (int)(32 * bq_F * 0.4) + 20;
    bq_G = bq_F + (int)(2.55 * bq_NT / 32.0) + 4;
    int K = 0;
    while (3.4949 * (double)(1L << K) <= Dd + 15) K++;
    bq_u32 *one = bq_nb(bq_G);
    one[bq_F] = 1;
    bq_u32 **Z = (bq_u32 **)malloc((size_t)(K + 1) * sizeof(bq_u32 *));
    bq_u32 **B = (bq_u32 **)malloc((size_t)(K + 1) * sizeof(bq_u32 *));
    bq_u32 *tmp = bq_nb(bq_G), *tmp2 = bq_nb(bq_G);
    for (int j = 0; j <= K; j++) {
        long s = 5L << j;
        bq_u32 *eta = bq_nb(bq_G);
        bq_series(eta, s, 0);
        bq_pow2neg(tmp, s - 1);
        bq_sub(tmp2, one, tmp);
        Z[j] = bq_nb(bq_G);
        bq_div_fix(Z[j], eta, tmp2);
        free(eta);
    }
    for (int j = 0; j < K; j++) {
        B[j] = bq_nb(bq_G);
        bq_series(B[j], 5L << j, 1);
    }
    bq_u32 *P = bq_nb(bq_G), *Qj = bq_nb(bq_G), *num = bq_nb(bq_G), *den = bq_nb(bq_G);
    bq_copy(P, one);
    for (int j = K - 1; j >= 0; j--) {
        long s = 5L << j;
        bq_mul_fix(num, B[j], Z[j]);
        bq_pow2neg(tmp, s);
        bq_add(tmp, one, tmp);
        bq_mul_fix(den, tmp, Z[j + 1]);
        bq_div_fix(Qj, num, den);
        bq_div_fix(tmp2, P, Qj);
        bq_sqrt(P, tmp2, one);
    }
    if (bq_dig) free(bq_dig);
    bq_dig = (unsigned char *)malloc((size_t)ndig);
    for (int i = 0; i < ndig; i++) {
        bq_u64 carry = 0;
        for (int j = 0; j < bq_F; j++) {
            bq_u64 cur = (bq_u64)P[j] * 10u + carry;
            P[j] = (bq_u32)cur; carry = cur >> 32;
        }
        bq_dig[i] = (unsigned char)carry;
    }
    bq_have = (idx_t)ndig;
    for (int j = 0; j <= K; j++) free(Z[j]);
    for (int j = 0; j < K; j++) free(B[j]);
    free(Z); free(B); free(one); free(tmp); free(tmp2);
    free(P); free(Qj); free(num); free(den);
}

seq_t a(idx_t n) {
    if (n >= bq_have) bq_gen(n + 1);
    return (seq_t)bq_dig[n];
}
