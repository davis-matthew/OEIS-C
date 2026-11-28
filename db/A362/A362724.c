/*
 * A362724  a(n) = [x^n] E(x)^n, where E(x) = exp( Sum_{k >= 1}
 *          A005258(k)*x^k/k ).
 * https://oeis.org/A362724
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = [x^n] E(x)^n, E(x) = exp( Sum_{k>=1} A005258(k)*x^k/k ).
 *            * With F(x) = E(x)^n = Sum f_m x^m: x*F'(x) = n*F(x)*Sum_{k>=1}
 *            A005258(k)*x^k, * so f_0 = 1, f_m = (n/m) * Sum_{k=1..m}
 *            A005258(k)*f_{m-k}; a(n) = f_n. * A005258(k) = Sum_{j=0..k}
 *            binomial(k,j)^2*binomial(k+j,j); * (k+1)^2*A(k+1) =...
 * Range:     u8 n <= 2, u16 n <= 4, u32 n <= 8, u64 n <= 16, u128 n <= 32,
 *            big any n
 * Validated: full, pass, 801 terms through n = 800 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include "../utils/mem.h"

static bool a362724_is_fixed_width(void)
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

static idx_t a362724_gcd(idx_t x, idx_t y)
{
    while (y != 0) {
        idx_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

#define A362724_PMAX 200

static seq_t a362724_row[2 * A362724_PMAX + 2];
static seq_t a362724_bn[A362724_PMAX + 1];

/* A005258(n) exact modulo 2^w via Pascal's triangle (adds/mults only). */
static seq_t a362724_apery_pascal(idx_t n)
{
    idx_t m, j, k;
    seq_t sum = 0;
    for (j = 0; j <= 2 * n + 1; j++) a362724_row[j] = 0;
    a362724_row[0] = 1;
    for (m = 0; m <= 2 * n; m++) {
        if (m > 0) {
            for (j = m; j >= 1; j--)
                a362724_row[j] = a362724_row[j] + a362724_row[j - 1];
        }
        if (m == n) {
            for (k = 0; k <= n; k++) a362724_bn[k] = a362724_row[k];
        }
        if (m >= n) {
            k = m - n;
            sum += a362724_bn[k] * a362724_bn[k] * a362724_row[k];
        }
    }
    return sum;
}

seq_t a(idx_t n)
{
    idx_t m, k;
    seq_t result;
    seq_t *A;
    seq_t *f;
    bool fixed;

    if (n == 0) return 1;

    A = mem_new(seq_t, n + 1);
    f = mem_new(seq_t, n + 1);
    fixed = a362724_is_fixed_width();

    if (fixed && n <= A362724_PMAX) {
        for (k = 0; k <= n; k++)
            A[k] = a362724_apery_pascal(k);
    } else {
        A[0] = 1;
        A[1] = 3;
        for (k = 1; k < n; k++) {
            seq_t K = (seq_t)k;
            seq_t K1 = K + 1;
            A[k + 1] = ((K * K * 11 + K * 11 + 3) * A[k] + K * K * A[k - 1]) / (K1 * K1);
        }
    }

    f[0] = 1;
    for (m = 1; m <= n; m++) {
        seq_t s = 0;
        idx_t g, mg, ng;
        for (k = 1; k <= m; k++)
            s += A[k] * f[m - k];
        /* f_m = n*s/m = (s / (m/g)) * (n/g), g = gcd(n,m); exact division */
        g = a362724_gcd(n, m);
        mg = m / g;
        ng = n / g;
        f[m] = (s / (seq_t)mg) * (seq_t)ng;
    }
    result = f[n];

    mem_free(A);
    mem_free(f);
    return result;
}
