/*
 * A054935  Number of planar maps with n edges up to orientation-preserving
 *          duality.
 * https://oeis.org/A054935
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(2k+1) = A006384(2k+1)/2, a(2k) = (A006384(2k) + A006849(k))/2
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 12, u64 n <= 22, u128 n <= 41,
 *            big any n
 * Validated: full, pass, 200 terms through n = 200 (2026-11-26)
 * Helpers:   central_binomial, gcd_u64, pow3, totient_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/central_binomial.h"
#include "../utils/gcd_u64.h"
#include "../utils/pow3.h"
#include "../utils/totient_u64.h"

/* ---------------- A006384 ---------------- */

static bool A006384_seq_is_fixed_width(void)
{
    seq_t t = 1;
    int i;
    for (i = 0; i < 256; i++) {
        t *= 2;
        if (t == 0)
            return true;
    }
    return false;
}

static seq_t A006384_catalan(idx_t m) {
    return central_binomial(m) / (seq_t)(m + 1);
}

typedef struct { seq_t q, r; } A006384_qr_t;

static void A006384_qr_add(A006384_qr_t *acc, seq_t t, seq_t D) {
    acc->q += t / D;
    acc->r += t % D;
    if (acc->r >= D) { acc->r -= D; acc->q += 1; }
}

static A006384_qr_t A006384_aprime_qr(idx_t m, seq_t D) {
    A006384_qr_t res;
    seq_t x = 2 * A006384_catalan(m);
    uint64_t d = m + 2;
    uint64_t g = gcd_u64((uint64_t)(x % (seq_t)d), d);
    x /= (seq_t)g;
    seq_t y = pow3(m) / (seq_t)(d / g);
    seq_t xr = x % D;
    seq_t t = xr * y;
    res.q = (x / D) * y + t / D;
    res.r = t % D;
    return res;
}

static seq_t A006384_a(idx_t n) {
    if (n == 0) return 1;
    if (A006384_seq_is_fixed_width() && n > 100) return 0;

    seq_t D = (seq_t)2 * (seq_t)n;
    A006384_qr_t acc = A006384_aprime_qr(n, D);

    for (idx_t k = 1; k < n; k++) {
        if (n % k == 0) {
            seq_t t = (seq_t)totient_u64(n / k) * pow3(k) * central_binomial(k);
            A006384_qr_add(&acc, t, D);
        }
    }

    seq_t F = 0;
    if (n % 2 == 0) {
        idx_t m = (n - 2) / 2;
        A006384_qr_t e = A006384_aprime_qr(m, D);
        seq_t c = (seq_t)(2 * m + 1) * (seq_t)(m + 1);
        seq_t rc = e.r * c;
        A006384_qr_add(&acc, e.q * c * D, D);
        A006384_qr_add(&acc, rc, D);
    } else {
        idx_t m = (n - 1) / 2;
        F = pow3(m) * A006384_catalan(m);
    }

    return acc.q + acc.r / D + F;
}

/* ---------------- A006849 ---------------- */

#define A006849_SMALL_MAX 200

static seq_t A006849_mul(seq_t x, seq_t y) {
    return x * (y + 0u);
}

static seq_t A006849_pow3(idx_t e) {
    seq_t r = 1;
    idx_t i;
    for (i = 0; i < e; i++) r = A006849_mul(r, (seq_t)3);
    return r;
}

static seq_t A006849_half3m1(idx_t e) {
    seq_t h = 0;
    idx_t i;
    for (i = 0; i < e; i++) h = A006849_mul(h, (seq_t)3) + 1;
    return h;
}

static void A006849_catalan_halves(idx_t m, seq_t *C, seq_t *H) {
    idx_t j, i;
    C[0] = 1;
    H[0] = 0;
    for (j = 1; j <= m; j++) {
        seq_t S = 0;
        for (i = 0; 2 * i + 1 < j; i++) S += A006849_mul(C[i], C[j - 1 - i]);
        if (j % 2 == 1) {
            idx_t h = (j - 1) / 2;
            seq_t sq = A006849_mul(C[h], C[h]);
            seq_t hs = A006849_mul(C[h], H[h]);
            if (C[h] % 2 == 1) hs += H[h];
            C[j] = S + S + sq;
            H[j] = S + hs;
        } else {
            C[j] = S + S;
            H[j] = S;
        }
    }
}

static seq_t A006849_b005159(idx_t m) {
    seq_t b = 1;
    idx_t i;
    for (i = 1; i <= m; i++) {
        b = A006849_mul(b, (seq_t)(6 * (2 * i - 1)));
        b /= (seq_t)(i + 1);
    }
    return b;
}

static seq_t A006849_a(idx_t n) {
    if (n <= A006849_SMALL_MAX) {
        seq_t C[A006849_SMALL_MAX + 1], H[A006849_SMALL_MAX + 1];
        A006849_catalan_halves(n, C, H);
        if (n % 2 == 0) {
            return A006849_mul(A006849_pow3(n), H[n]);
        } else {
            idx_t k = (n + 1) / 2;
            seq_t p2 = A006849_pow3(k - 1);
            seq_t r = A006849_mul(A006849_pow3(n), H[n]) + A006849_mul(p2, H[k - 1]);
            if (C[n] % 2 == 1 && C[k - 1] % 2 == 1)
                r += A006849_mul(p2, A006849_half3m1(k) + 1);
            return r;
        }
    } else {
        if (n % 2 == 0) {
            return A006849_b005159(n) / 2;
        } else {
            idx_t k = (n + 1) / 2;
            return (A006849_b005159(n) + A006849_b005159(k - 1)) / 2;
        }
    }
}

/* ---------------- A054935 ---------------- */

seq_t a(idx_t n) {
    seq_t x = A006384_a(n);
    if (n % 2 == 1) return x / 2;
    seq_t y = A006849_a(n / 2);
    return x / 2 + y / 2 + (seq_t)((x & 1) & (y & 1));
}
