/*
 * A362732  a(n) = [x^n] E(x)^n, where E(x) = exp( Sum_{k >= 1}
 *          A006480(k)*x^k/k ).
 * https://oeis.org/A362732
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = [x^n] E(x)^n, E(x) = exp(Sum_{k>=1} A006480(k)*x^k/k).
 *            With F = E^n: m*f(m) = n*Sum_{k=1..m} A006480(k)*f(m-k), f(0) =
 *            1, a(n) = f(n)
 * Range:     u8 n <= 2, u16 n <= 3, u32 n <= 6, u64 n <= 12, u128 n <= 24,
 *            big any n
 * Validated: full, pass, 621 terms through n = 620 (2026-11-26)
 * Helpers:   gcd_idx, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/gcd_idx.h"
#include "../utils/mem.h"

static seq_t A006480_next(seq_t r, idx_t k) {
    idx_t f1 = 3 * k, f2 = 3 * k - 1, f3 = 3 * k - 2;
    idx_t den = k * k * k;
    idx_t g;
    g = gcd_idx(f1, den); f1 /= g; den /= g;
    g = gcd_idx(f2, den); f2 /= g; den /= g;
    g = gcd_idx(f3, den); f3 /= g; den /= g;
    if (den != 1) {
        seq_t d = (seq_t)den;
        if (d == 0) d = 1;
        r /= d;
    }
    r *= (seq_t)f1;
    r *= (seq_t)f2;
    r *= (seq_t)f3;
    return r;
}

seq_t a(idx_t n) {
    if (n == 0) return 1;
    idx_t sz = n + 1;
    seq_t *c = mem_new(seq_t, sz);
    seq_t *f = mem_new(seq_t, sz);
    idx_t m, k;
    c[0] = 1;
    for (k = 1; k <= n; k++) c[k] = A006480_next(c[k - 1], k);
    f[0] = 1;
    for (m = 1; m <= n; m++) {
        seq_t s = 0;
        for (k = 1; k <= m; k++) s += c[k] * f[m - k];
        f[m] = s * (seq_t)n / (seq_t)m;
    }
    seq_t res = f[n];
    mem_free(c);
    mem_free(f);
    return res;
}
