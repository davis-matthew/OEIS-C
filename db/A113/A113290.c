/*
 * A113290  Matrix logarithm of triangle A113287.
 * https://oeis.org/A113290
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   a(n) = T(r,c) of L = log(T) = Sum_{k>=1} (-1)^(k+1) (T-I)^k / k,
 *            the matrix logarithm of the triangle T = A113287, n = r(r+1)/2 +
 *            c
 * Range:     i8 n <= 14, i16 n <= 28, i32 n <= 65, i64 n <= 65, i128 n <= 65,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 65 (2026-11-21)
 * Helpers:   binomial, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/binomial.h"
#include "../utils/mem.h"

static idx_t A113287_row_of_index(idx_t n)
{
    idx_t low = 0, high = n, mid, tri;
    idx_t r = 0;
    while (low <= high)
    {
        mid = low + (high - low) / 2;
        tri = mid * (mid + 1) / 2;
        if (tri <= n) { r = mid; low = mid + 1; }
        else {
            if (mid == 0) break;
            high = mid - 1;
        }
    }
    return r;
}

static seq_t A113287_w_value(idx_t p, idx_t c)
{
    if (c > p) return 0;
    seq_t sum = 0;
    for (idx_t i = 0; i <= (p < c ? p : c); ++i) {
        seq_t bin = binomial(p - i, c - i);
        seq_t term = bin;
        term *= (seq_t)(i + 1);
        term *= (seq_t)(p - i + 1);
        if (((p - i) & 1) != 0) term = -term;
        sum += term;
    }
    return sum;
}

static seq_t A113287_a(idx_t n)
{
    idx_t r = A113287_row_of_index(n);
    idx_t c = n - r * (r + 1) / 2;
    if (r == c) return (seq_t)1;
    seq_t w1 = 0, w2 = 0;
    if (r >= 2) w1 = A113287_w_value(r - 2, c);
    if (r >= 1) w2 = A113287_w_value(r - 1, c);
    return w1 + (seq_t)2 * w2;
}

static seq_t A113290_gcd(seq_t a, seq_t b)
{
    while (b != 0) { seq_t t = a % b; a = b; b = t; }
    return a;
}

seq_t a(idx_t n)
{
    idx_t r = A113287_row_of_index(n);
    idx_t c = n - r * (r + 1) / 2;
    if (c >= r) return (seq_t)0;
    size_t N = (size_t)r + 1;

    seq_t *M = mem_new(seq_t, N * N);
    seq_t *P = mem_new(seq_t, N * N);
    seq_t *Q = mem_new(seq_t, N * N);
    seq_t *acc = mem_new(seq_t, N * N);

    for (size_t i = 0; i < N; i++)
        for (size_t j = 0; j <= i; j++) {
            seq_t v = A113287_a((idx_t)(i * (i + 1) / 2 + j));
            if (i == j) v = v - 1;
            M[i * N + j] = v;
            P[i * N + j] = v;
        }

    seq_t D = 1;
    for (size_t k = 2; k < N; k++) {
        seq_t g = A113290_gcd(D, (seq_t)k);
        D = D / g * (seq_t)k;
    }

    for (size_t k = 1; k < N; k++) {
        seq_t coef = D / (seq_t)k;
        if ((k & 1) == 0) coef = -coef;
        for (size_t i = 0; i < N; i++)
            for (size_t j = 0; j <= i; j++)
                acc[i * N + j] += coef * P[i * N + j];
        if (k + 1 < N) {
            for (size_t i = 0; i < N; i++)
                for (size_t j = 0; j <= i; j++) {
                    seq_t s = 0;
                    for (size_t m = j; m <= i; m++)
                        s += P[i * N + m] * M[m * N + j];
                    Q[i * N + j] = s;
                }
            for (size_t i = 0; i < N * N; i++) P[i] = Q[i];
        }
    }

    seq_t res = acc[(size_t)r * N + (size_t)c] / D;
    mem_free(M);
    mem_free(P);
    mem_free(Q);
    mem_free(acc);
    return res;
}
