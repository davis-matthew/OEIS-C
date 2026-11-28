/*
 * A334449  Decimal expansion of Product_{k>=1} (1 + 1/A002144(k)^5).
 * https://oeis.org/A334449
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, cons
 * Formula:   A334449 = Product_{p prime == 1 mod 4} (1 + p^-5), via log Q =
 *            (1/2)log P(5) - Sum_{j>=1} 2^-(j+1) log P(5*2^j), where P(s) =
 *            Prod (1+p^-s)/(1-p^-s) = 2^s*beta(s)*zeta(s)/((2^s+1)*zeta(2s)).
 *            Computed in multiprecision fixed point (Borwein acceleration for
 *            eta and beta)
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
#include <math.h>

typedef uint32_t fx_u32;
typedef uint64_t fx_u64;

static int fxW, fxFR;
static fx_u32 *fxPB;

static fx_u32 *fx_new(void) { return (fx_u32 *)calloc((size_t)fxW, 4); }
static void fx_zero_set(fx_u32 *a) { memset(a, 0, (size_t)fxW * 4); }
static void fx_one(fx_u32 *a) { fx_zero_set(a); a[fxFR] = 1; }
static void fx_copy(fx_u32 *d, const fx_u32 *s) { memcpy(d, s, (size_t)fxW * 4); }
static int fx_is_zero(const fx_u32 *a) {
    for (int i = 0; i < fxW; i++) if (a[i]) return 0;
    return 1;
}
static int fx_cmp(const fx_u32 *a, const fx_u32 *b) {
    for (int i = fxW - 1; i >= 0; i--) {
        if (a[i] != b[i]) return a[i] > b[i] ? 1 : -1;
    }
    return 0;
}
static void fx_add(fx_u32 *a, const fx_u32 *b) {
    fx_u64 c = 0;
    for (int i = 0; i < fxW; i++) {
        fx_u64 t = (fx_u64)a[i] + b[i] + c;
        a[i] = (fx_u32)t; c = t >> 32;
    }
}
static void fx_sub(fx_u32 *a, const fx_u32 *b) {
    int64_t br = 0;
    for (int i = 0; i < fxW; i++) {
        int64_t t = (int64_t)a[i] - (int64_t)b[i] - br;
        if (t < 0) { t += ((int64_t)1 << 32); br = 1; } else br = 0;
        a[i] = (fx_u32)t;
    }
}
static void fx_mul_small(fx_u32 *a, fx_u32 m) {
    fx_u64 c = 0;
    for (int i = 0; i < fxW; i++) {
        fx_u64 t = (fx_u64)a[i] * m + c;
        a[i] = (fx_u32)t; c = t >> 32;
    }
}
static void fx_div_small(fx_u32 *a, fx_u32 d) {
    fx_u64 r = 0;
    for (int i = fxW - 1; i >= 0; i--) {
        fx_u64 t = (r << 32) | a[i];
        a[i] = (fx_u32)(t / d); r = t % d;
    }
}
static void fx_pow2neg(fx_u32 *a, long e) {
    fx_zero_set(a);
    long bp = 32L * fxFR - e;
    if (bp < 0) return;
    a[bp / 32] |= (fx_u32)1 << (bp % 32);
}
static void fx_mul(fx_u32 *out, const fx_u32 *a, const fx_u32 *b) {
    int W = fxW;
    memset(fxPB, 0, (size_t)2 * W * 4);
    for (int i = 0; i < W; i++) {
        if (!a[i]) continue;
        fx_u64 c = 0;
        for (int j = 0; j < W; j++) {
            fx_u64 cur = (fx_u64)a[i] * b[j] + fxPB[i + j] + c;
            fxPB[i + j] = (fx_u32)cur; c = cur >> 32;
        }
        fxPB[i + W] = (fx_u32)c;
    }
    for (int i = 0; i < W; i++) out[i] = fxPB[fxFR + i];
}
/* out = a / b in fixed point (bit-serial restoring division) */
static void fx_div(fx_u32 *out, const fx_u32 *a, const fx_u32 *b) {
    int W = fxW;
    fx_u32 *R = (fx_u32 *)calloc((size_t)W + 1, 4);
    fx_u32 *Q = (fx_u32 *)calloc((size_t)W, 4);
    long total = 32L * (W + fxFR);
    for (long p = total - 1; p >= 0; p--) {
        int bit = 0;
        if (p >= 32L * fxFR) {
            long q = p - 32L * fxFR;
            if (q < 32L * W) bit = (a[q / 32] >> (q % 32)) & 1;
        }
        fx_u32 c = (fx_u32)bit;
        for (int i = 0; i <= W; i++) {
            fx_u32 nc = R[i] >> 31;
            R[i] = (R[i] << 1) | c; c = nc;
        }
        int ge = 1;
        if (R[W] == 0) {
            ge = 1;
            for (int i = W - 1; i >= 0; i--) {
                if (R[i] != b[i]) { ge = R[i] > b[i]; break; }
            }
        }
        if (ge) {
            int64_t br = 0;
            for (int i = 0; i <= W; i++) {
                int64_t bv = (i < W) ? (int64_t)b[i] : 0;
                int64_t t = (int64_t)R[i] - bv - br;
                if (t < 0) { t += ((int64_t)1 << 32); br = 1; } else br = 0;
                R[i] = (fx_u32)t;
            }
            if (p < 32L * W) Q[p / 32] |= (fx_u32)1 << (p % 32);
        }
    }
    memcpy(out, Q, (size_t)W * 4);
    free(R); free(Q);
}

/* Borwein-accelerated sum_{k>=0} (-1)^k (m*k+1)^-s */
static void fx_altsum(fx_u32 *out, uint32_t s, uint32_t m, int nt) {
    fx_u32 *v = fx_new(), *T = fx_new(), *aP = fx_new(), *aN = fx_new();
    fx_u32 *a = fx_new(), *r = fx_new(), *res = fx_new(), *tm = fx_new();
    fx_one(v);
    for (int k = nt - 1; k >= 0; k--) {
        fx_add(T, v);
        fx_u32 base = (fx_u32)m * (fx_u32)k + 1;
        int skip = 0;
        if (base == 1) fx_one(a);
        else if ((double)s * log2((double)base) > 32.0 * fxFR + 8) { skip = 1; }
        else {
            fx_one(r); fx_div_small(r, base);
            fx_one(res);
            uint32_t e = s;
            while (e) {
                if (e & 1) fx_mul(res, res, r);
                e >>= 1;
                if (e) fx_mul(r, r, r);
            }
            fx_copy(a, res);
        }
        if (!skip && !fx_is_zero(a)) {
            fx_mul(tm, T, a);
            if (k & 1) fx_add(aN, tm); else fx_add(aP, tm);
        }
        fx_mul_small(v, (fx_u32)((fx_u64)(2 * k + 1) * (2 * k + 2)));
        fx_div_small(v, (fx_u32)(4ULL * (fx_u64)(nt + k) * (fx_u64)(nt - k)));
    }
    fx_add(T, v);
    fx_sub(aP, aN);
    fx_div(out, aP, T);
    free(v); free(T); free(aP); free(aN); free(a); free(r); free(res); free(tm);
}

/* natural log of P(s), 0 if not above 1 */
static void fx_logP(fx_u32 *out, uint32_t s, int nt) {
    fx_u32 *e1 = fx_new(), *e2 = fx_new(), *bt = fx_new();
    fx_u32 *f1 = fx_new(), *f2 = fx_new(), *f3 = fx_new(), *t = fx_new();
    fx_u32 *num = fx_new(), *den = fx_new(), *one = fx_new(), *P = fx_new();
    fx_one(one);
    fx_altsum(e1, s, 1, nt);
    fx_altsum(e2, 2 * s, 1, nt);
    fx_altsum(bt, s, 2, nt);
    fx_pow2neg(t, 2L * s - 1); fx_copy(f1, one); fx_sub(f1, t);
    fx_pow2neg(t, (long)s - 1); fx_copy(f2, one); fx_sub(f2, t);
    fx_pow2neg(t, (long)s);     fx_copy(f3, one); fx_add(f3, t);
    fx_mul(num, bt, e1); fx_mul(num, num, f1);
    fx_mul(den, e2, f2); fx_mul(den, den, f3);
    fx_div(P, num, den);
    fx_zero_set(out);
    if (fx_cmp(P, one) > 0) {
        fx_u32 *d = fx_new(), *sm = fx_new(), *z = fx_new(), *z2 = fx_new();
        fx_u32 *term = fx_new(), *sum = fx_new(), *q = fx_new();
        fx_copy(d, P); fx_sub(d, one);
        fx_copy(sm, P); fx_add(sm, one);
        fx_div(z, d, sm);
        fx_mul(z2, z, z);
        fx_copy(term, z);
        for (fx_u32 k = 1; !fx_is_zero(term); k += 2) {
            fx_copy(q, term); fx_div_small(q, k);
            fx_add(sum, q);
            fx_mul(term, term, z2);
        }
        fx_copy(out, sum); fx_add(out, sum);
        free(d); free(sm); free(z); free(z2); free(term); free(sum); free(q);
    }
    free(e1); free(e2); free(bt); free(f1); free(f2); free(f3); free(t);
    free(num); free(den); free(one); free(P);
}

static unsigned char *a334449_digs = NULL;
static idx_t a334449_have = 0;

static void a334449_compute(idx_t nd) {
    fxFR = (int)(nd * 3.3220 + 170) / 32 + 1;
    int nt = (int)(32.0 * fxFR * 0.4) + 12;
    int IL = nt / 40 + 3;
    fxW = fxFR + IL;
    fxPB = (fx_u32 *)calloc((size_t)2 * fxW, 4);

    fx_u32 *pos = fx_new(), *neg = fx_new(), *lp = fx_new();
    fx_logP(lp, 5, nt);
    fx_copy(pos, lp); fx_div_small(pos, 2);
    for (int j = 1; ; j++) {
        uint32_t s = 5u << j;
        if ((double)s > 32.0 * fxFR / 2.0 + 8) break;
        fx_logP(lp, s, nt);
        fx_div_small(lp, (fx_u32)1 << (j + 1));
        fx_add(neg, lp);
    }
    fx_sub(pos, neg);  /* log Q */

    fx_u32 *term = fx_new(), *sum = fx_new();
    fx_one(term); fx_one(sum);
    for (fx_u32 k = 1; k < 100000; k++) {
        fx_mul(term, term, pos);
        fx_div_small(term, k);
        if (fx_is_zero(term)) break;
        fx_add(sum, term);
    }

    unsigned char *d = (unsigned char *)malloc((size_t)nd);
    d[0] = (unsigned char)sum[fxFR];
    for (int i = fxFR; i < fxW; i++) sum[i] = 0;
    for (idx_t i = 1; i < nd; i++) {
        fx_mul_small(sum, 10);
        d[i] = (unsigned char)sum[fxFR];
        for (int j = fxFR; j < fxW; j++) sum[j] = 0;
    }
    if (a334449_digs) free(a334449_digs);
    a334449_digs = d;
    a334449_have = nd;
    free(pos); free(neg); free(lp); free(term); free(sum); free(fxPB);
    fxPB = NULL;
}

seq_t a(idx_t n) {
    if (n < 1) return (seq_t)0;
    if (n > a334449_have) {
        idx_t nd = n + 10;
        if (nd < 2 * a334449_have) nd = 2 * a334449_have;
        if (nd < 120) nd = 120;
        a334449_compute(nd);
    }
    return (seq_t)a334449_digs[n - 1];
}
