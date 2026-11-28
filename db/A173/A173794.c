/*
 * A173794  Partial sums of A006384.
 * https://oeis.org/A173794
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=0..n} A006384(i), where A006384 is the number of
 *            sensed planar maps with i edges
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 12, u64 n <= 22, u128 n <= 41,
 *            big any n
 * Validated: full, pass, 901 terms through n = 900 (2026-11-26)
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

static bool A173794_seq_is_fixed_width(void)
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

static seq_t A173794_catalan(idx_t m) {
    return central_binomial(m) / (seq_t)(m + 1);
}

typedef struct { seq_t q, r; } A173794_qr_t;

static void A173794_qr_add(A173794_qr_t *acc, seq_t t, seq_t D) {
    acc->q += t / D;
    acc->r += t % D;
    if (acc->r >= D) { acc->r -= D; acc->q += 1; }
}

static A173794_qr_t A173794_aprime_qr(idx_t m, seq_t D) {
    A173794_qr_t res;
    seq_t x = 2 * A173794_catalan(m);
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
    if (A173794_seq_is_fixed_width() && n > 100) return 0;

    seq_t D = (seq_t)2 * (seq_t)n;
    A173794_qr_t acc = A173794_aprime_qr(n, D);

    for (idx_t k = 1; k < n; k++) {
        if (n % k == 0) {
            seq_t t = (seq_t)totient_u64(n / k) * pow3(k) * central_binomial(k);
            A173794_qr_add(&acc, t, D);
        }
    }

    seq_t F = 0;
    if (n % 2 == 0) {
        idx_t m = (n - 2) / 2;
        A173794_qr_t e = A173794_aprime_qr(m, D);
        seq_t c = (seq_t)(2 * m + 1) * (seq_t)(m + 1);
        seq_t rc = e.r * c;
        A173794_qr_add(&acc, e.q * c * D, D);
        A173794_qr_add(&acc, rc, D);
    } else {
        idx_t m = (n - 1) / 2;
        F = pow3(m) * A173794_catalan(m);
    }

    return acc.q + acc.r / D + F;
}

seq_t a(idx_t n) {
    seq_t s = 0;
    for (idx_t i = 0; i <= n; i++) {
        s += A006384_a(i);
    }
    return s;
}
