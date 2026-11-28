/*
 * A027523  Second diagonal of A027517.
 * https://oeis.org/A027523
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   A = B^3 with B[i,j] = A008284(i,j)/p(i) for j<=i (0 otherwise),
 *            p = A000041. Row n of A is written over its common denominator
 *            L(n) = lcm of the reduced denominators of A[n,1..n] (that is the
 *            A027517 triangle), and a(n) = A[n,n-1]*L(n). Computed exactly:
 *            with M = lcm(p(1..n)) and D = p(n)*M^2, Y[...
 * Range:     u8 n <= 4, u16 n <= 5, u32 n <= 13, u64 n <= 22, u128 n <= 24,
 *            big any n
 * Validated: partial, pass, 23 terms through n = 24 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

#ifdef __cplusplus
typedef seq_t A027523_wt;
#else
typedef unsigned __int128 A027523_wt;
#endif

static A027523_wt A027523_gcd(A027523_wt x, A027523_wt y)
{
    while (y != 0) {
        A027523_wt t = x % y;
        x = y;
        y = t;
    }
    return x;
}

seq_t a(idx_t n)
{
    size_t m = (size_t)n;
    size_t W = m + 1;
    size_t i, j, k;

    /* partition numbers p[0..m] */
    A027523_wt *p = mem_new(A027523_wt, W);
    p[0] = 1;
    for (i = 1; i <= m; ++i)
        for (j = i; j <= m; ++j)
            p[j] = p[j] + p[j - i];

    /* T(i,j): partitions of i into exactly j parts */
    A027523_wt *T = mem_new(A027523_wt, W * W);
    T[0] = 1;
    for (i = 1; i <= m; ++i)
        for (j = 1; j <= i; ++j) {
            A027523_wt v = T[(i - 1) * W + (j - 1)];
            if (i - j >= j) v = v + T[(i - j) * W + j];
            T[i * W + j] = v;
        }

    /* M = lcm(p(1..m)), q[i] = M / p(i) */
    A027523_wt M = 1;
    for (i = 1; i <= m; ++i) {
        A027523_wt g = A027523_gcd(M, p[i]);
        M = M / g * p[i];
    }
    A027523_wt *q = mem_new(A027523_wt, W);
    for (i = 1; i <= m; ++i) q[i] = M / p[i];

    /* Y[j] = p(n)*M * (row n of B^2)[j] */
    A027523_wt *Y = mem_new(A027523_wt, W);
    for (j = 1; j <= m; ++j) {
        A027523_wt s = 0;
        for (i = j; i <= m; ++i)
            s = s + T[m * W + i] * T[i * W + j] * q[i];
        Y[j] = s;
    }

    /* X[k] = p(n)*M^2 * (row n of B^3)[k] */
    A027523_wt *X = mem_new(A027523_wt, W);
    for (k = 1; k <= m; ++k) {
        A027523_wt s = 0;
        for (j = k; j <= m; ++j)
            s = s + Y[j] * T[j * W + k] * q[j];
        X[k] = s;
    }

    A027523_wt D = p[m] * M * M;

    /* L = lcm of reduced denominators of row n */
    A027523_wt L = 1;
    for (k = 1; k <= m; ++k) {
        A027523_wt g = A027523_gcd(X[k], D);
        A027523_wt d = D / g;
        A027523_wt h = A027523_gcd(L, d);
        L = L / h * d;
    }

    A027523_wt g1 = A027523_gcd(X[m - 1], D);
    A027523_wt d1 = D / g1;
    A027523_wt res = (X[m - 1] / g1) * (L / d1);

    mem_free(p);
    mem_free(T);
    mem_free(q);
    mem_free(Y);
    mem_free(X);
    return (seq_t)res;
}
