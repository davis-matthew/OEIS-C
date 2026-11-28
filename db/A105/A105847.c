/*
 * A105847  Inverse binomial transform of number triangle A105632.
 * https://oeis.org/A105847
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, sign, tabl
 * Formula:   T(n,k) = [x^(n-k)] (1+x)^(-k) * G_k(x), with G_0 =
 *            (1-sqrt(1-4x^2))/(2x^2) and G_k = Sum_{j=0..k-1}
 *            C(k-1,j)*Catalan(j)*x^(2j)/(1-4x^2)^(j+1/2) for k>=1; a(n) is
 *            T(r,k) read by rows (A105847, offset 0)
 * Range:     i8 n <= 46, i16 n <= 78, i32 n <= 78, i64 n <= 78, i128 n <= 78,
 *            big any n
 * Validated: partial, pass, 79 terms through n = 78 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>

static seq_t A105847_bin(long long n, long long k) {
    if (k < 0 || k > n) return 0;
    if (k > n - k) k = n - k;
    seq_t r = 1;
    for (long long i = 1; i <= k; i++) {
        r = r * (seq_t)(n - k + i) / (seq_t)i;
    }
    return r;
}

static seq_t A105847_cat(long long j) {
    return A105847_bin(2 * j, j) / (seq_t)(j + 1);
}

/* coefficient of y^i in (1-4y)^(-(j+1/2)) */
static seq_t A105847_c(long long j, long long i) {
    seq_t c = 1;
    for (long long t = 0; t < i; t++) {
        c = c * (seq_t)(2 * (2 * j + 2 * t + 1)) / (seq_t)(t + 1);
    }
    return c;
}

static seq_t A105847_g(long long k, long long e) {
    if (e & 1) return 0;
    long long m = e / 2;
    if (k == 0) return A105847_cat(m);
    seq_t s = 0;
    for (long long j = 0; j <= m && j <= k - 1; j++) {
        s += A105847_bin(k - 1, j) * A105847_cat(j) * A105847_c(j, m - j);
    }
    return s;
}

seq_t a(idx_t n) {
    long long r = 0;
    while ((idx_t)(r + 1) * (idx_t)(r + 2) / 2 <= n) r++;
    long long k = (long long)(n - (idx_t)r * (idx_t)(r + 1) / 2);
    long long d = r - k;
    if (k == 0) return A105847_g(0, d);
    seq_t tot = 0;
    for (long long s = 0; s <= d; s++) {
        seq_t g = A105847_g(k, d - s);
        if (g == 0) continue;
        seq_t term = A105847_bin(k + s - 1, s) * g;
        if (s & 1) tot -= term; else tot += term;
    }
    return tot;
}
