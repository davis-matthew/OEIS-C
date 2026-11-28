/*
 * A197003  Decimal expansion of the slope of the line y=mx which meets the
 *          curve y=cos(x+Pi/4) orthogonally over the interval [0, 2*Pi] (as
 *          in A197002).
 * https://oeis.org/A197003
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, cons
 * Formula:   a(n) = n-th digit of m = sqrt(2-2*sqrt(1-d^2))/d, d = A003957
 *            (Dottie number, d=cos d); d found by Newton with big fixed-point
 *            arithmetic
 * Range:     u8 n <= 101, u16 n <= 101, u32 n <= 101, u64 n <= 101,
 *            u128 n <= 101, big any n
 * Validated: partial, pass, 101 terms through n = 101 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef uint32_t u32_;
typedef uint64_t u64_;

static int cmp_l(const u32_ *a, const u32_ *b, int len) {
    for (int i = len - 1; i >= 0; i--) {
        if (a[i] != b[i]) return a[i] < b[i] ? -1 : 1;
    }
    return 0;
}
static void add_l(u32_ *r, const u32_ *a, const u32_ *b, int len) {
    u64_ c = 0;
    for (int i = 0; i < len; i++) {
        u64_ cur = (u64_)a[i] + b[i] + c;
        r[i] = (u32_)cur;
        c = cur >> 32;
    }
}
static void sub_l(u32_ *r, const u32_ *a, const u32_ *b, int len) {
    int64_t br = 0;
    for (int i = 0; i < len; i++) {
        int64_t cur = (int64_t)a[i] - (int64_t)b[i] - br;
        if (cur < 0) { cur += ((int64_t)1 << 32); br = 1; } else br = 0;
        r[i] = (u32_)cur;
    }
}
static int is_zero_l(const u32_ *a, int len) {
    for (int i = 0; i < len; i++) if (a[i]) return 0;
    return 1;
}
static void shr1_l(u32_ *a, int len) {
    for (int i = 0; i < len; i++) {
        a[i] = (a[i] >> 1) | (i + 1 < len ? (a[i + 1] << 31) : 0);
    }
}
static void shl1_l(u32_ *a, int len) {
    for (int i = len - 1; i >= 0; i--) {
        a[i] = (a[i] << 1) | (i > 0 ? (a[i - 1] >> 31) : 0);
    }
}

static void mul_fx(u32_ *r, const u32_ *a, const u32_ *b, int N, int F, u32_ *tmp) {
    memset(tmp, 0, sizeof(u32_) * 2 * N);
    for (int i = 0; i < N; i++) {
        if (!a[i]) continue;
        u64_ carry = 0;
        for (int j = 0; j < N; j++) {
            u64_ cur = (u64_)tmp[i + j] + (u64_)a[i] * b[j] + carry;
            tmp[i + j] = (u32_)cur;
            carry = cur >> 32;
        }
        tmp[i + N] = (u32_)carry;
    }
    for (int k = 0; k < N; k++) r[k] = tmp[k + F];
}

static void div_small(u32_ *a, int N, u32_ k) {
    u64_ rem = 0;
    for (int i = N - 1; i >= 0; i--) {
        u64_ cur = (rem << 32) | a[i];
        a[i] = (u32_)(cur / k);
        rem = cur % k;
    }
}

/* q = a / b in fixed point */
static void div_fx(u32_ *q, const u32_ *a, const u32_ *b, int N, int F) {
    int TB = 32 * (N + F);
    u32_ *Q = (u32_ *)calloc(N + F, sizeof(u32_));
    u32_ *R = (u32_ *)calloc(N + 1, sizeof(u32_));
    u32_ *B = (u32_ *)calloc(N + 1, sizeof(u32_));
    memcpy(B, b, sizeof(u32_) * N);
    for (int i = TB - 1; i >= 0; i--) {
        u32_ bit = 0;
        if (i >= 32 * F) {
            int p = i - 32 * F;
            bit = (a[p >> 5] >> (p & 31)) & 1;
        }
        shl1_l(R, N + 1);
        R[0] |= bit;
        if (cmp_l(R, B, N + 1) >= 0) {
            sub_l(R, R, B, N + 1);
            Q[i >> 5] |= (u32_)1 << (i & 31);
        }
    }
    for (int k = 0; k < N; k++) q[k] = Q[k];
    free(Q); free(R); free(B);
}

static void sqrt_fx(u32_ *r, const u32_ *x, int N, int F) {
    int W = N + F;
    u32_ *X = (u32_ *)calloc(W, sizeof(u32_));
    u32_ *res = (u32_ *)calloc(W, sizeof(u32_));
    u32_ *bit = (u32_ *)calloc(W, sizeof(u32_));
    u32_ *t = (u32_ *)calloc(W, sizeof(u32_));
    for (int i = 0; i < N; i++) X[i + F] = x[i];
    for (int p = 32 * W - 2; p >= 0; p -= 2) {
        bit[p >> 5] = (u32_)1 << (p & 31);
        add_l(t, res, bit, W);
        if (cmp_l(X, t, W) >= 0) {
            sub_l(X, X, t, W);
            shr1_l(res, W);
            add_l(res, res, bit, W);
        } else {
            shr1_l(res, W);
        }
        bit[p >> 5] = 0;
    }
    for (int k = 0; k < N; k++) r[k] = res[k];
    free(X); free(res); free(bit); free(t);
}

static unsigned char *g_dig = 0;
static idx_t g_cnt = 0;

static void compute_digits(idx_t D) {
    int bits = (int)((double)(D + 25) * 3.33 + 64);
    int F = (bits + 31) / 32 + 2;
    int N = F + 1;
    u32_ *w = (u32_ *)calloc(N, sizeof(u32_));
    u32_ *tmp = (u32_ *)calloc(2 * N, sizeof(u32_));
    u32_ *t = (u32_ *)calloc(N, sizeof(u32_));
    u32_ *acc[4];
    for (int i = 0; i < 4; i++) acc[i] = (u32_ *)calloc(N, sizeof(u32_));
    u32_ *c = (u32_ *)calloc(N, sizeof(u32_));
    u32_ *s = (u32_ *)calloc(N, sizeof(u32_));
    u32_ *Dn = (u32_ *)calloc(N, sizeof(u32_));
    u32_ *dl = (u32_ *)calloc(N, sizeof(u32_));
    u32_ *q = (u32_ *)calloc(N, sizeof(u32_));
    u32_ *one = (u32_ *)calloc(N, sizeof(u32_));
    u32_ *two = (u32_ *)calloc(N, sizeof(u32_));
    one[F] = 1; two[F] = 2;

    double x0 = 0.7390851332151607;
    double y = x0 * 4294967296.0;
    u32_ h = (u32_)y;
    y = (y - (double)h) * 4294967296.0;
    w[F - 1] = h;
    w[F - 2] = (u32_)y;

    for (int it = 0; it < 80; it++) {
        for (int i = 0; i < 4; i++) memset(acc[i], 0, sizeof(u32_) * N);
        memset(t, 0, sizeof(u32_) * N);
        t[F] = 1;
        for (u32_ k = 0;; k++) {
            if (k > 0) {
                mul_fx(t, t, w, N, F, tmp);
                div_small(t, N, k);
            }
            if (is_zero_l(t, N)) break;
            int which = k & 1, neg = (k >> 1) & 1;
            u32_ *A = acc[which * 2 + neg];
            add_l(A, A, t, N);
        }
        sub_l(c, acc[0], acc[1], N);
        sub_l(s, acc[2], acc[3], N);
        add_l(Dn, s, one, N);
        int pos = cmp_l(w, c, N) >= 0;
        if (pos) sub_l(dl, w, c, N); else sub_l(dl, c, w, N);
        div_fx(q, dl, Dn, N, F);
        if (pos) sub_l(w, w, q, N); else add_l(w, w, q, N);
        int small = 1;
        for (int i = 1; i < N; i++) if (q[i]) small = 0;
        if (small && q[0] <= 16) break;
    }

    /* m = sqrt(2/(1+sqrt(1-w^2))) */
    mul_fx(t, w, w, N, F, tmp);
    sub_l(t, one, t, N);
    sqrt_fx(s, t, N, F);
    add_l(Dn, s, one, N);
    div_fx(q, two, Dn, N, F);
    sqrt_fx(c, q, N, F);

    free(g_dig);
    g_dig = (unsigned char *)malloc((size_t)D + 1);
    g_dig[0] = (unsigned char)c[F];
    u32_ *f = (u32_ *)calloc(F, sizeof(u32_));
    for (int i = 0; i < F; i++) f[i] = c[i];
    for (idx_t d = 1; d < D; d++) {
        u64_ carry = 0;
        for (int i = 0; i < F; i++) {
            u64_ cur = (u64_)f[i] * 10 + carry;
            f[i] = (u32_)cur;
            carry = cur >> 32;
        }
        g_dig[d] = (unsigned char)carry;
    }
    g_cnt = D;
    free(f);
    free(w); free(tmp); free(t);
    for (int i = 0; i < 4; i++) free(acc[i]);
    free(c); free(s); free(Dn); free(dl); free(q); free(one); free(two);
}

seq_t a(idx_t n) {
    if (n < 1) return (seq_t)0;
    if (n > g_cnt) {
        idx_t D = n + 30;
        if (D < 2 * g_cnt) D = 2 * g_cnt;
        if (D < 128) D = 128;
        compute_digits(D);
    }
    return (seq_t)g_dig[n - 1];
}
