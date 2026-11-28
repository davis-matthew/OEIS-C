/*
 * A130078  Largest 2^x dividing A001623(n), the number of reduced three-line
 *          Latin rectangles.
 * https://oeis.org/A130078
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A006519(A001623(n)); A001623(n) is computed modulo 2^128
 *            from the rook-polynomial / inclusion-exclusion formula for
 *            three-line Latin rectangles, and a(n) = 2^(v2(M) -
 *            v2((n-1)(n-2))) where M = (n-1)(n-2)*A001623(n)
 * Range:     u8 n <= 11, u16 n <= 17, u32 n <= 35, u64 n <= 35, u128 n <= 35,
 *            big any n
 * Validated: partial, pass, 33 terms through n = 35 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"

typedef unsigned __int128 A130078_u128;

static int A130078_ctz128(A130078_u128 x) {
    int c = 0;
    if (x == 0) return 128;
    while ((x & 1) == 0) { x >>= 1; c++; }
    return c;
}

/* M mod 2^128, where M / ((n-1)(n-2)) = A001623(n) */
static A130078_u128 A130078_M(int N) {
    int W = N + 1;
    int CS = 2 * N + 2;
    A130078_u128 *C = (A130078_u128 *)calloc((size_t)CS * CS, sizeof(A130078_u128));
    A130078_u128 *F = (A130078_u128 *)calloc((size_t)W * W, sizeof(A130078_u128));
    for (int i = 0; i < CS; i++) {
        C[(size_t)i * CS] = 1;
        for (int j = 1; j <= i; j++)
            C[(size_t)i * CS + j] = C[(size_t)(i - 1) * CS + j - 1] +
                                    (j <= i - 1 ? C[(size_t)(i - 1) * CS + j] : 0);
    }
    F[0] = 1;
    for (int t = 1; t <= N; t++) {
        for (int m = 2; m <= t; m++) {
            A130078_u128 coef = 1;
            for (int q = 1; q < m; q++) coef *= (A130078_u128)(t - q);
            int rem = t - m;
            for (int k = 0; k <= t; k++) {
                A130078_u128 s = 0;
                for (int j = 0; j <= m && j <= k; j++) {
                    if (k - j > rem) continue;
                    A130078_u128 r;
                    if (j == 0) r = 1;
                    else {
                        /* j-matchings in a 2m-cycle: C(2m-j,j) + C(2m-j-1,j-1) */
                        int L = 2 * m;
                        r = C[(size_t)(L - j) * CS + j] + C[(size_t)(L - j - 1) * CS + (j - 1)];
                    }
                    s += r * F[(size_t)rem * W + (k - j)];
                }
                F[(size_t)t * W + k] += coef * s;
            }
        }
    }
    A130078_u128 pos = 0, neg = 0, fact = 1;
    for (int k = N; k >= 0; k--) {
        if (k < N) fact *= (A130078_u128)(N - k);
        A130078_u128 term = fact * F[(size_t)N * W + k];
        if (k % 2 == 0) pos += term; else neg += term;
    }
    free(C);
    free(F);
    return pos - neg;
}

seq_t a(idx_t n) {
    int N = (int)n;
    A130078_u128 M = A130078_M(N);
    int v = A130078_ctz128(M);
    A130078_u128 d = (A130078_u128)(N - 1) * (A130078_u128)(N - 2);
    v -= A130078_ctz128(d);
    seq_t r = 1;
    for (int i = 0; i < v; i++) r *= 2;
    return r;
}
