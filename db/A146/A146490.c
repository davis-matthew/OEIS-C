/*
 * A146490  Decimal expansion of Product_{q in A001358} (1-1/(q^3*(q-1))).
 * https://oeis.org/A146490
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, cons, less
 * Formula:   log of product = sum_{s>=4} (1-p_s)/s * P_2(s), p_s =
 *            p_{s-1}+p_{s-4} (p_0=4,p_1=p_2=p_3=1), P_2(s) = (P(s)^2+P(2s))/2
 *            over semiprimes, P(s) = sum_{k>=1} mu(k)/k*log(zeta(k*s));
 *            computed in 480-bit fixed point (Borwein zeta), then exp and
 *            digit extraction
 * Range:     u8 n <= 56, u16 n <= 56, u32 n <= 56, u64 n <= 56, u128 n <= 56,
 *            big any n
 * Validated: partial, pass, 57 terms through n = 56 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

#define A146490_L 40
#define A146490_FL 15
#define A146490_M 480
#define A146490_N 195
#define A146490_SM 320
#define A146490_D 90

typedef uint32_t a146490_u32;
typedef uint64_t a146490_u64;

static a146490_u32 a146490_dk[A146490_N + 1][A146490_L];
static a146490_u32 a146490_pos[A146490_M + 1][A146490_L];
static a146490_u32 a146490_neg[A146490_M + 1][A146490_L];
static a146490_u32 a146490_lz[A146490_M + 1][A146490_L];
static a146490_u32 a146490_Pz[A146490_M + 1][A146490_L];
static a146490_u32 a146490_ps[A146490_SM + 1][A146490_L];
static int a146490_ready = 0;
static int a146490_dig[A146490_D];

static void bz(a146490_u32 *a) { for (int i = 0; i < A146490_L; i++) a[i] = 0; }
static void bc(a146490_u32 *d, const a146490_u32 *s) { for (int i = 0; i < A146490_L; i++) d[i] = s[i]; }
static int blen(const a146490_u32 *a) {
    int i = A146490_L;
    while (i > 0 && a[i - 1] == 0) i--;
    return i;
}
static void badd(a146490_u32 *a, const a146490_u32 *b) {
    a146490_u64 c = 0;
    for (int i = 0; i < A146490_L; i++) {
        a146490_u64 t = (a146490_u64)a[i] + b[i] + c;
        a[i] = (a146490_u32)t;
        c = t >> 32;
    }
}
static void bsub(a146490_u32 *a, const a146490_u32 *b) {
    int64_t br = 0;
    for (int i = 0; i < A146490_L; i++) {
        int64_t t = (int64_t)a[i] - (int64_t)b[i] - br;
        if (t < 0) { t += ((int64_t)1 << 32); br = 1; } else br = 0;
        a[i] = (a146490_u32)t;
    }
}
static void bshl1(a146490_u32 *a) {
    a146490_u32 c = 0;
    for (int i = 0; i < A146490_L; i++) {
        a146490_u32 n = a[i] >> 31;
        a[i] = (a[i] << 1) | c;
        c = n;
    }
}
static void bshr1(a146490_u32 *a) {
    a146490_u32 c = 0;
    for (int i = A146490_L - 1; i >= 0; i--) {
        a146490_u32 n = a[i] & 1;
        a[i] = (a[i] >> 1) | (c << 31);
        c = n;
    }
}
static void bmulsmall(a146490_u32 *a, a146490_u32 m) {
    a146490_u64 c = 0;
    for (int i = 0; i < A146490_L; i++) {
        a146490_u64 t = (a146490_u64)a[i] * m + c;
        a[i] = (a146490_u32)t;
        c = t >> 32;
    }
}
static void bdivsmall(a146490_u32 *a, a146490_u32 d) {
    a146490_u64 r = 0;
    for (int i = A146490_L - 1; i >= 0; i--) {
        a146490_u64 cur = (r << 32) | a[i];
        a[i] = (a146490_u32)(cur / d);
        r = cur % d;
    }
}
static void bmulraw(const a146490_u32 *a, const a146490_u32 *b, a146490_u32 *out) {
    for (int i = 0; i < 2 * A146490_L; i++) out[i] = 0;
    int la = blen(a), lb = blen(b);
    for (int i = 0; i < la; i++) {
        a146490_u64 c = 0;
        for (int j = 0; j < lb; j++) {
            a146490_u64 t = (a146490_u64)a[i] * b[j] + out[i + j] + c;
            out[i + j] = (a146490_u32)t;
            c = t >> 32;
        }
        out[i + lb] = (a146490_u32)c;
    }
}
static void bmulfix(const a146490_u32 *a, const a146490_u32 *b, a146490_u32 *r) {
    a146490_u32 tmp[2 * A146490_L];
    bmulraw(a, b, tmp);
    for (int i = 0; i < A146490_L; i++) r[i] = tmp[i + A146490_FL];
}
static void bdiv(const a146490_u32 *num, const a146490_u32 *den, a146490_u32 *q) {
    a146490_u32 rem[A146490_L];
    int n = blen(den) + 1;
    if (n > A146490_L) n = A146490_L;
    bz(q);
    for (int i = 0; i < A146490_L; i++) rem[i] = 0;
    int top = blen(num) * 32 - 1;
    for (int bit = top; bit >= 0; bit--) {
        a146490_u32 c = (num[bit >> 5] >> (bit & 31)) & 1;
        for (int i = 0; i < n; i++) {
            a146490_u32 nx = rem[i] >> 31;
            rem[i] = (rem[i] << 1) | c;
            c = nx;
        }
        int ge = 1;
        for (int i = n - 1; i >= 0; i--) {
            a146490_u32 dv = (i < A146490_L) ? den[i] : 0;
            if (rem[i] != dv) { ge = rem[i] > dv; break; }
        }
        if (ge) {
            int64_t br = 0;
            for (int i = 0; i < n; i++) {
                int64_t t = (int64_t)rem[i] - (int64_t)den[i] - br;
                if (t < 0) { t += ((int64_t)1 << 32); br = 1; } else br = 0;
                rem[i] = (a146490_u32)t;
            }
            q[bit >> 5] |= (a146490_u32)1 << (bit & 31);
        }
    }
}
static void bfdiv(const a146490_u32 *x, const a146490_u32 *y, a146490_u32 *q) {
    a146490_u32 tmp[A146490_L];
    bz(tmp);
    for (int i = 0; i + A146490_FL < A146490_L; i++) tmp[i + A146490_FL] = x[i];
    bdiv(tmp, y, q);
}

static int a146490_mu(int k) {
    int r = 1;
    for (int p = 2; p * p <= k; p++) {
        if (k % p == 0) {
            k /= p;
            if (k % p == 0) return 0;
            r = -r;
        }
    }
    if (k > 1) r = -r;
    return r;
}

static void a146490_init(void) {
    const int FL = A146490_FL, M = A146490_M, N = A146490_N;
    a146490_u32 one[A146490_L];
    bz(one);
    one[FL] = 1;

    /* Borwein d_k */
    {
        a146490_u32 t[A146490_L], acc[A146490_L];
        bz(t); t[0] = 1;
        bz(acc); acc[0] = 1;
        bc(a146490_dk[0], acc);
        for (int i = 0; i < N; i++) {
            bmulsmall(t, (a146490_u32)(4 * (N + i) * (N - i)));
            bdivsmall(t, (a146490_u32)(2 * i + 1));
            bdivsmall(t, (a146490_u32)(2 * i + 2));
            badd(acc, t);
            bc(a146490_dk[i + 1], acc);
        }
    }
    for (int m = 0; m <= M; m++) { bz(a146490_pos[m]); bz(a146490_neg[m]); }
    for (int k = 0; k < N; k++) {
        a146490_u32 num[A146490_L], tmp[A146490_L], w[A146490_L], p[A146490_L], pr[A146490_L];
        bc(num, a146490_dk[N]);
        bsub(num, a146490_dk[k]);
        bz(tmp);
        for (int i = 0; i + FL < A146490_L; i++) tmp[i + FL] = num[i];
        bdiv(tmp, a146490_dk[N], w);
        bz(p); p[FL] = 1;
        for (int m = 1; m <= M; m++) {
            bdivsmall(p, (a146490_u32)(k + 1));
            if (blen(p) == 0) break;
            if (m >= 2) {
                bmulfix(w, p, pr);
                if (k & 1) badd(a146490_neg[m], pr); else badd(a146490_pos[m], pr);
            }
        }
    }
    /* zeta and log zeta */
    for (int m = 2; m <= M; m++) {
        a146490_u32 S[A146490_L], den[A146490_L], sub[A146490_L], z[A146490_L];
        bc(S, a146490_pos[m]);
        bsub(S, a146490_neg[m]);
        bc(den, one);
        bz(sub);
        int idx = FL * 32 + 1 - m;
        sub[idx >> 5] |= (a146490_u32)1 << (idx & 31);
        bsub(den, sub);
        bfdiv(S, den, z);
        a146490_u32 y[A146490_L], zp[A146490_L], t[A146490_L], t2[A146490_L], term[A146490_L], sum[A146490_L], tt[A146490_L];
        bc(y, z); bsub(y, one);
        bc(zp, z); badd(zp, one);
        bfdiv(y, zp, t);
        bmulfix(t, t, t2);
        bc(term, t);
        bc(sum, t);
        for (int i = 1; i < 2000; i++) {
            bmulfix(term, t2, term);
            if (blen(term) == 0) break;
            bc(tt, term);
            bdivsmall(tt, (a146490_u32)(2 * i + 1));
            badd(sum, tt);
        }
        bshl1(sum);
        bc(a146490_lz[m], sum);
    }
    /* prime zeta P(s) */
    for (int s = 2; s <= M; s++) {
        a146490_u32 pp[A146490_L], nn[A146490_L], tmp[A146490_L];
        bz(pp); bz(nn);
        for (int k = 1; k * s <= M; k++) {
            int mu = a146490_mu(k);
            if (mu == 0) continue;
            bc(tmp, a146490_lz[k * s]);
            bdivsmall(tmp, (a146490_u32)k);
            if (mu > 0) badd(pp, tmp); else badd(nn, tmp);
        }
        bsub(pp, nn);
        bc(a146490_Pz[s], pp);
    }
    /* power sums p_s */
    for (int s = 0; s <= A146490_SM; s++) bz(a146490_ps[s]);
    a146490_ps[0][0] = 4;
    a146490_ps[1][0] = 1; a146490_ps[2][0] = 1; a146490_ps[3][0] = 1;
    for (int s = 4; s <= A146490_SM; s++) {
        bc(a146490_ps[s], a146490_ps[s - 1]);
        badd(a146490_ps[s], a146490_ps[s - 4]);
    }
    /* X = -log(product) */
    a146490_u32 X[A146490_L];
    bz(X);
    for (int s = 4; s <= A146490_SM; s++) {
        a146490_u32 sq[A146490_L], pm[A146490_L], out[2 * A146490_L], r[A146490_L], rawone[A146490_L];
        bmulfix(a146490_Pz[s], a146490_Pz[s], sq);
        if (2 * s <= M) badd(sq, a146490_Pz[2 * s]);
        bshr1(sq);
        bc(pm, a146490_ps[s]);
        bz(rawone); rawone[0] = 1;
        bsub(pm, rawone);
        bmulraw(sq, pm, out);
        for (int i = 0; i < A146490_L; i++) r[i] = out[i];
        bdivsmall(r, (a146490_u32)s);
        badd(X, r);
    }
    /* exp(-X) */
    a146490_u32 term[A146490_L], pp[A146490_L], nn[A146490_L];
    bc(term, one); bc(pp, one); bz(nn);
    for (int i = 1; i < 2000; i++) {
        bmulfix(term, X, term);
        bdivsmall(term, (a146490_u32)i);
        if (blen(term) == 0) break;
        if (i & 1) badd(nn, term); else badd(pp, term);
    }
    bsub(pp, nn);
    for (int d = 0; d < A146490_D; d++) {
        bmulsmall(pp, 10);
        a146490_dig[d] = (int)pp[FL];
        pp[FL] = 0;
    }
    a146490_ready = 1;
}

seq_t a(idx_t n) {
    if (!a146490_ready) a146490_init();
    if (n >= (idx_t)A146490_D) return (seq_t)0;
    return (seq_t)a146490_dig[(int)n];
}
