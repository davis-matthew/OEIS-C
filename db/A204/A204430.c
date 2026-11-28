/*
 * A204430  Permanent of the n-th principal submatrix of A204429.
 * https://oeis.org/A204430
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = permanent of the n X n matrix M(i,j) = (2*i+2*j) mod 3
 *            (A204429 read as a symmetric array); computed by summing over
 *            3x3 class-count tables, since M(i,j) depends only on (i+j) mod 3
 * Range:     u8 n <= 5, u16 n <= 8, u32 n <= 12, u64 n <= 20, u128 n <= 20,
 *            big any n
 * Validated: partial, pass, 20 terms through n = 20 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    long long N = (long long)n;
    long long R[3];
    R[0] = N / 3;
    R[1] = (N + 2) / 3;
    R[2] = (N + 1) / 3;
    long long W = N + 1;
    seq_t *B = mem_new(seq_t, W * W);
    for (long long i = 0; i <= N; i++) {
        B[i * W] = 1;
        for (long long j = 1; j <= i; j++) {
            seq_t v = B[(i - 1) * W + (j - 1)];
            if (j <= i - 1) v = v + B[(i - 1) * W + j];
            B[i * W + j] = v;
        }
    }
    seq_t *P = mem_new(seq_t, W + 1);
    P[0] = 1;
    for (long long i = 1; i <= N; i++) P[i] = P[i - 1] * 2;

    seq_t cf = 1;
    for (int k = 0; k < 3; k++) {
        for (long long i = 2; i <= R[k]; i++) cf = cf * (seq_t)i;
    }

    seq_t total = 0;
    for (long long x = 0; x <= R[0]; x++) {
        for (long long y = 0; y <= R[1]; y++) {
            long long z = R[0] - y;
            if (z < 0 || z > R[2]) continue;
            if (x + R[1] - y != R[1] + 0 * x + (R[1] - R[1])) {
                /* column 1 constraint: x + (R1-y) == C1 (= R1) */
                if (x + R[1] - y != R[1]) continue;
            }
            seq_t t = B[R[0] * W + x] * B[R[1] * W + y] * B[R[2] * W + z];
            t = t * cf;
            t = t * P[x + y + (R[2] - z)];
            total = total + t;
        }
    }
    mem_free(B);
    mem_free(P);
    return total;
}
