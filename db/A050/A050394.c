/*
 * A050394  Exponential reversion of partitions into distinct parts A000009.
 * https://oeis.org/A050394
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   E.g.f. A(x) = Sum a(n) x^n/n! satisfies Sum_{k>=1} A000009(k)
 *            A(x)^k/k! = x, so a(n) = [n=1] - Sum_{k=2..n} A000009(k) *
 *            B(n,k), where the partial Bell polynomials B(n,k) =
 *            Sum_{j=1..n-k+1} binomial(n-1,j-1) * a(j) * B(n-j,k-1), B(n,1) =
 *            a(n), a(1) = 1
 * Range:     i8 n <= 5, i16 n <= 8, i32 n <= 12, i64 n <= 19, i128 n <= 19,
 *            big any n
 * Validated: partial, pass, 19 terms through n = 19 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t *A394_vals = 0;
static idx_t A394_M = 0;

static void A394_build(idx_t M)
{
    size_t W = (size_t)M + 1;
    size_t n, k, j, m;
    seq_t *q = mem_new(seq_t, W);
    seq_t *C = mem_new(seq_t, W * W);
    seq_t *P = mem_new(seq_t, W * W);
    seq_t *a = mem_new(seq_t, W);

    /* A000009: partitions into distinct parts, product (1+x^m) */
    q[0] = 1;
    for (m = 1; m <= (size_t)M; m++) {
        for (n = (size_t)M; n >= m; n--) {
            q[n] += q[n - m];
            if (n == m) break;
        }
    }
    /* Pascal triangle */
    for (n = 0; n <= (size_t)M; n++) {
        C[n * W] = 1;
        for (j = 1; j <= n; j++) {
            C[n * W + j] = C[(n - 1) * W + j - 1] + (j <= n - 1 ? C[(n - 1) * W + j] : (seq_t)0);
        }
    }
    for (n = 1; n <= (size_t)M; n++) {
        seq_t s = 0;
        for (k = 2; k <= n; k++) {
            seq_t t = 0;
            for (j = 1; j + k <= n + 1; j++) {
                t += C[(n - 1) * W + (j - 1)] * a[j] * P[(k - 1) * W + (n - j)];
            }
            P[k * W + n] = t;
            s += q[k] * t;
        }
        a[n] = (seq_t)(n == 1 ? 1 : 0) - s;
        P[1 * W + n] = a[n];
    }
    if (A394_vals) mem_free(A394_vals);
    A394_vals = a;
    A394_M = M;
    mem_free(q);
    mem_free(C);
    mem_free(P);
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if (n > A394_M) {
        idx_t M = n < 32 ? 32 : n;
        A394_build(M);
    }
    return A394_vals[n];
}
