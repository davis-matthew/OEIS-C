/*
 * A326603  E.g.f.: Sum_{n>=0} (x^(2*n-1) + 1)^n * x^n * exp(-x^(2*n+1)) / n!,
 *          an even function.
 * https://oeis.org/A326603
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = sum over m = 0..2n, k = 0..m with j = (2n - m - k(2m-1))/
 *            (2m+1) a nonnegative integer of (-1)^j (2n)!/(k! (m-k)! j!), each
 *            term C(m,k) C(m+j,j) (2n)!/(m+j)!
 * Range:     i8 n <= 3, i16 n <= 3, i32 n <= 6, i64 n <= 10, i128 n <= 17,
 *            big any n
 * Validated: full, pass, 261 terms through n = 260 (2026-11-24)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

/* Coefficient of x^(2n)/(2n)! in sum_m (x^(2m-1) + 1)^m x^m exp(-x^(2m+1))/m!:
   x^(k(2m-1) + m + j(2m+1)) from C(m,k) x^(k(2m-1)) and (-1)^j x^(j(2m+1))/j!,
   so term = (-1)^j (2n)! C(m,k)/(m! j!) = (-1)^j C(m,k) C(m+j,j) (2n)!/(m+j)!.
   Only products, so it is exact mod 2^128 and therefore at every fixed width
   even where the terms overflow (the old code divided wrapped factorials:
   SIGFPE at i64, a(57) = 2). */
#ifdef __cplusplus
typedef seq_t A326603_t;
#else
typedef unsigned __int128 A326603_t;
#endif

seq_t a(idx_t n)
{
    long R = 2 * (long)n, r, i, m, k;
    A326603_t *C = mem_new(A326603_t, (size_t)((R + 1) * (R + 2) / 2));
    A326603_t *F = mem_new(A326603_t, (size_t)(R + 2));     /* F[t] = (2n)!/t! */
    A326603_t sum = 0;
#define A326603_B(r, i) C[(r) * ((r) + 1) / 2 + (i)]
    if (!C || !F) exit(EXIT_FAILURE);
    for (r = 0; r <= R; r++) {
        A326603_B(r, 0) = 1; A326603_B(r, r) = 1;
        for (i = 1; i < r; i++) A326603_B(r, i) = A326603_B(r - 1, i - 1) + A326603_B(r - 1, i);
    }
    F[R] = 1;
    for (r = R; r > 0; r--) F[r - 1] = F[r] * (A326603_t)r;
    for (m = 0; m <= R; m++)
        for (k = 0; k <= m; k++) {
            long rest = R - m - k * (2 * m - 1), j;
            if (rest < 0 || rest % (2 * m + 1)) continue;
            j = rest / (2 * m + 1);
            A326603_t t = A326603_B(m, k) * A326603_B(m + j, j) * F[m + j];
            if (j & 1) sum -= t; else sum += t;
        }
#undef A326603_B
    mem_free(C);
    mem_free(F);
    return (seq_t)sum;
}
