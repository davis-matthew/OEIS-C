/*
 * A334480  Decimal expansion of Product_{k>=1} (1 - 1/A007528(k)^3).
 * https://oeis.org/A334480
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, cons
 * Formula:   A334480 = Product_{p prime, p == 5 (mod 6)} (1 - 1/p^3). Digit
 *            a(n) is floor(10^(n+1)*C) mod 10. With R(s) = Product_{p == 2
 *            (mod 3)} (1 - p^-s), R(s)^2 = L(s)*R(2s) / (zeta(s)*(1-3^-s)),
 *            where L(s) = L(s, chi_3). So log R(3) = Sum_{j>=0} 2^-(j+1) *
 *            log(L(s_j)/(zeta(s_j)*(1-3^-s_j))) with s_j = 3...
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 106 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#define FX_MAXT 80
#define FX_MAXK 400
typedef uint32_t fx[FX_MAXT];

static int fx_T = 0;
static fx fx_BC[FX_MAXK + 2];
static fx fx_IFAC[2 * FX_MAXK + 6];
static int fx_bern_T = -1;
static int fx_bern_K = -1;
static int fx_cached_D = 0;
static fx fx_P5;

static bool fx_isneg(const uint32_t *a) { return (a[fx_T - 1] >> 31) != 0; }
static void fx_zero(uint32_t *a) { for (int i = 0; i < fx_T; i++) a[i] = 0; }
static void fx_copy(uint32_t *d, const uint32_t *s) { for (int i = 0; i < fx_T; i++) d[i] = s[i]; }
static void fx_set_int(uint32_t *a, uint32_t v) { fx_zero(a); a[fx_T - 1] = v; }
static bool fx_iszero(const uint32_t *a) {
    for (int i = 0; i < fx_T; i++) if (a[i]) return false;
    return true;
}
static void fx_add(uint32_t *r, const uint32_t *a, const uint32_t *b) {
    uint64_t c = 0;
    for (int i = 0; i < fx_T; i++) {
        uint64_t cur = (uint64_t)a[i] + b[i] + c;
        r[i] = (uint32_t)cur;
        c = cur >> 32;
    }
}
static void fx_negate(uint32_t *a) {
    uint64_t c = 1;
    for (int i = 0; i < fx_T; i++) {
        uint64_t cur = (uint64_t)(uint32_t)(~a[i]) + c;
        a[i] = (uint32_t)cur;
        c = cur >> 32;
    }
}
static void fx_sub(uint32_t *r, const uint32_t *a, const uint32_t *b) {
    fx nb;
    fx_copy(nb, b);
    fx_negate(nb);
    fx_add(r, a, nb);
}
static void fx_mul(uint32_t *r, const uint32_t *a, const uint32_t *b) {
    uint32_t A[FX_MAXT], B[FX_MAXT], P[2 * FX_MAXT];
    int T = fx_T, F = fx_T - 1;
    bool sa = fx_isneg(a), sb = fx_isneg(b);
    fx_copy(A, a);
    fx_copy(B, b);
    if (sa) fx_negate(A);
    if (sb) fx_negate(B);
    for (int i = 0; i < 2 * T; i++) P[i] = 0;
    for (int i = 0; i < T; i++) {
        uint64_t carry = 0;
        for (int j = 0; j < T; j++) {
            uint64_t cur = (uint64_t)P[i + j] + (uint64_t)A[i] * B[j] + carry;
            P[i + j] = (uint32_t)cur;
            carry = cur >> 32;
        }
        P[i + T] = (uint32_t)carry;
    }
    for (int i = 0; i < T; i++) r[i] = P[F + i];
    if (sa != sb) fx_negate(r);
}
static void fx_mul_small(uint32_t *a, uint32_t m) {
    uint64_t c = 0;
    for (int i = 0; i < fx_T; i++) {
        uint64_t cur = (uint64_t)a[i] * m + c;
        a[i] = (uint32_t)cur;
        c = cur >> 32;
    }
}
static void fx_div_small(uint32_t *a, uint32_t d) {
    bool ng = fx_isneg(a);
    if (ng) fx_negate(a);
    uint64_t rem = 0;
    for (int i = fx_T - 1; i >= 0; i--) {
        uint64_t cur = (rem << 32) | a[i];
        a[i] = (uint32_t)(cur / d);
        rem = cur % d;
    }
    if (ng) fx_negate(a);
}
/* r = n^-s */
static void fx_inv_pow(uint32_t *r, uint32_t n, int s) {
    fx_set_int(r, 1);
    for (int i = 0; i < s; i++) {
        fx_div_small(r, n);
        if (fx_iszero(r)) break;
    }
}
/* r = 1/y for y in [1,2) (Newton) */
static void fx_recip(uint32_t *r, const uint32_t *y) {
    fx x, yx, two, nx;
    fx_zero(x);
    x[fx_T - 2] = 0x80000000u;
    fx_set_int(two, 2);
    for (int it = 0; it < 16; it++) {
        fx_mul(yx, y, x);
        fx_sub(yx, two, yx);
        fx_mul(nx, x, yx);
        bool same = true;
        for (int i = 0; i < fx_T; i++) if (nx[i] != x[i]) { same = false; break; }
        fx_copy(x, nx);
        if (same) break;
    }
    fx_copy(r, x);
}
/* BC[k] = B_{2k}/(2k)! */
static void fx_bern_init(int K) {
    fx_set_int(fx_IFAC[0], 1);
    for (int m = 1; m <= 2 * K + 1; m++) {
        fx_copy(fx_IFAC[m], fx_IFAC[m - 1]);
        fx_div_small(fx_IFAC[m], (uint32_t)m);
    }
    for (int k = 1; k <= K; k++) {
        int n = 2 * k;
        fx acc, tmp;
        fx_copy(acc, fx_IFAC[n + 1]);
        fx_copy(tmp, fx_IFAC[n]);
        fx_div_small(tmp, 2);
        fx_sub(acc, acc, tmp);
        for (int j = 1; j < k; j++) {
            fx_mul(tmp, fx_BC[j], fx_IFAC[n + 1 - 2 * j]);
            fx_add(acc, acc, tmp);
        }
        fx_zero(fx_BC[k]);
        fx_sub(fx_BC[k], fx_BC[k], acc);
    }
    fx_bern_T = fx_T;
    fx_bern_K = K;
}
/* r = Sum_{m>=0} (M + h*m)^-s via Euler-Maclaurin */
static void fx_hz(uint32_t *r, int s, uint32_t M, uint32_t h, int K) {
    fx p, t, tmp, term;
    fx_inv_pow(p, M, s);
    fx_copy(r, p);
    fx_mul_small(r, M);
    fx_div_small(r, h * (uint32_t)(s - 1));
    fx_copy(tmp, p);
    fx_div_small(tmp, 2);
    fx_add(r, r, tmp);
    fx_copy(t, p);
    fx_mul_small(t, (uint32_t)s * h);
    fx_div_small(t, M);
    for (int k = 1; k <= K; k++) {
        fx_mul(term, fx_BC[k], t);
        fx_add(r, r, term);
        if (k < K) {
            fx_mul_small(t, (uint32_t)(s + 2 * k - 1) * (uint32_t)(s + 2 * k) * h * h);
            fx_div_small(t, M * M);
        }
    }
}
static void fx_zeta_L(uint32_t *zs, uint32_t *ls, int s, uint32_t N, int K) {
    fx pw, tmp;
    fx_set_int(zs, 1);
    fx_set_int(ls, 1);
    for (uint32_t n = 2; n < N; n++) {
        fx_inv_pow(pw, n, s);
        if (fx_iszero(pw)) break;
        fx_add(zs, zs, pw);
        if (n % 3 == 1) fx_add(ls, ls, pw);
        else if (n % 3 == 2) fx_sub(ls, ls, pw);
    }
    fx_hz(tmp, s, N, 1, K);
    fx_add(zs, zs, tmp);
    fx_hz(tmp, s, N + 1, 3, K);
    fx_add(ls, ls, tmp);
    fx_hz(tmp, s, N + 2, 3, K);
    fx_sub(ls, ls, tmp);
}
static void fx_build(int D) {
    fx_T = D / 9 + 5;
    if (fx_T > FX_MAXT) fx_T = FX_MAXT;
    int K = D / 2 + 40;
    if (K > FX_MAXK) K = FX_MAXK;
    uint32_t N = 3u * (uint32_t)K;
    fx_bern_init(K);

    fx logR, one, zs, ls, t3, den, rd, y, om, op, rp, u, u2, pw, sum, tmp;
    fx_zero(logR);
    fx_set_int(one, 1);
    for (int j = 0;; j++) {
        int s = 3 << j;
        fx_zeta_L(zs, ls, s, N, K);
        fx_inv_pow(t3, 3, s);
        fx_sub(tmp, one, t3);
        fx_mul(den, zs, tmp);
        fx_recip(rd, den);
        fx_mul(y, ls, rd);
        fx_sub(om, one, y);
        fx_add(op, one, y);
        fx_recip(rp, op);
        fx_mul(u, om, rp);
        fx_mul(u2, u, u);
        fx_copy(pw, u);
        fx_zero(sum);
        for (int k = 0; k < 100000; k++) {
            fx_copy(tmp, pw);
            fx_div_small(tmp, (uint32_t)(2 * k + 1));
            fx_add(sum, sum, tmp);
            fx_mul(pw, pw, u2);
            if (fx_iszero(pw)) break;
        }
        fx_div_small(sum, 1u << j);
        fx_sub(logR, logR, sum);
        if ((long long)s * 10 >= 35LL * (D + 40)) break;
    }
    /* exp(logR) */
    fx term, res;
    fx_set_int(term, 1);
    fx_set_int(res, 1);
    for (int k = 1; k < 5000; k++) {
        fx_mul(term, term, logR);
        fx_div_small(term, (uint32_t)k);
        if (fx_iszero(term)) break;
        fx_add(res, res, term);
    }
    fx_mul_small(res, 8);
    fx_div_small(res, 7);
    fx_copy(fx_P5, res);
    fx_cached_D = D;
}

seq_t a(idx_t n) {
    if (n > 600) return 0;
    int need = (int)n + 40;
    if (fx_cached_D < need) {
        int D = ((need + 63) / 64) * 64;
        if (D < 192) D = 192;
        if (D > 650) D = 650;
        fx_build(D);
    }
    fx c;
    fx_copy(c, fx_P5);
    unsigned dig = 0;
    for (idx_t i = 0; i <= n; i++) {
        fx_mul_small(c, 10);
        dig = c[fx_T - 1];
        c[fx_T - 1] = 0;
    }
    return (seq_t)dig;
}
