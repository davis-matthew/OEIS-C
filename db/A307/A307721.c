/*
 * A307721  a(n) = x(y(n)) - y(x(n)) where x = A302128 and y = A005350.
 * https://oeis.org/A307721
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = x(y(n)) - y(x(n)), x = A302128, y = A005350. x(n) =
 *            x(x(n-2)) + x(n-x(n-1)), x(1)=x(2)=x(3)=1; y(n) = y(y(n-1)) +
 *            y(n-y(n-1)), y(1)=y(2)=y(3)=1
 * Range:     i8 n <= 10000, i16 n <= 10000, i32 n <= 10000, i64 n <= 10000,
 *            i128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static uint64_t *A307721_X = NULL;
static uint64_t *A307721_Y = NULL;
static idx_t A307721_cap = 0;

static void A307721_build(idx_t N)
{
    free(A307721_X);
    free(A307721_Y);
    A307721_X = (uint64_t *)calloc((size_t)N + 4, sizeof(uint64_t));
    A307721_Y = (uint64_t *)calloc((size_t)N + 4, sizeof(uint64_t));
    A307721_cap = N;
    for (int i = 1; i <= 3; i++) {
        A307721_X[i] = 1;
        A307721_Y[i] = 1;
    }
    for (idx_t i = 4; i <= N; i++) {
        uint64_t p = A307721_X[i - 1];
        uint64_t q = A307721_X[i - 2];
        A307721_X[i] = A307721_X[q] + A307721_X[i - p];
        uint64_t r = A307721_Y[i - 1];
        A307721_Y[i] = A307721_Y[r] + A307721_Y[i - r];
    }
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    if (n > A307721_cap) {
        idx_t N = A307721_cap ? A307721_cap : 1024;
        while (N < n) N *= 2;
        A307721_build(N);
    }
    uint64_t xn = A307721_X[n];
    uint64_t yn = A307721_Y[n];
    return (seq_t)A307721_X[yn] - (seq_t)A307721_Y[xn];
}
