/*
 * A186039  a(n) = (-1)^A186038(n).
 * https://oeis.org/A186039
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, easy
 * Formula:   a(n) = (-1)^A186038(n), A186038(n) = min(v_3(A002426(n)), n),
 *            A002426(n) = Sum_{k=0..floor(n/2)} n!/(k!^2*(n-2k)!), summed
 *            modulo 3^40
 * Range:     i8 n <= 1000, i16 n <= 1000, i32 n <= 1000, i64 n <= 1000,
 *            i128 n <= 1000, big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

typedef unsigned __int128 A186039_u128;

static const uint64_t A186039_M = 12157665459056928801ULL; /* 3^40 */
#define A186039_K 40

static uint64_t A186039_mm(uint64_t x, uint64_t y) {
    return (uint64_t)(((A186039_u128)x * y) % A186039_M);
}

static uint64_t A186039_addm(uint64_t x, uint64_t y) {
    /* x, y < M; avoid 64-bit overflow since 2*M > 2^64 */
    if (y >= A186039_M - x) return y - (A186039_M - x);
    return x + y;
}

static uint64_t A186039_inv(uint64_t u) {
    /* Newton/Hensel iteration for inverse of a unit modulo 3^40 */
    uint64_t x = (u % 3 == 1) ? 1 : 2;
    int it;
    for (it = 0; it < 7; it++) {
        uint64_t ax = A186039_mm(u, x);
        uint64_t t = A186039_addm(2, A186039_M - ax);
        x = A186039_mm(x, t);
    }
    return x;
}

seq_t a(idx_t n) {
    size_t N = (size_t)n;
    uint64_t *U = (uint64_t *)malloc((N + 1) * sizeof(uint64_t));
    uint64_t *IU = (uint64_t *)malloc((N + 1) * sizeof(uint64_t));
    uint64_t *V = (uint64_t *)malloc((N + 1) * sizeof(uint64_t));
    uint64_t *unit = (uint64_t *)malloc((N + 1) * sizeof(uint64_t));
    uint64_t pw3[A186039_K];
    uint64_t sum = 0;
    size_t m, k;
    int v, i;

    pw3[0] = 1;
    for (i = 1; i < A186039_K; i++) pw3[i] = pw3[i - 1] * 3;

    U[0] = 1; V[0] = 0; unit[0] = 1;
    for (m = 1; m <= N; m++) {
        uint64_t x = (uint64_t)m, c = 0;
        while (x % 3 == 0) { x /= 3; c++; }
        unit[m] = x % A186039_M;
        U[m] = A186039_mm(U[m - 1], unit[m]);
        V[m] = V[m - 1] + c;
    }
    IU[N] = A186039_inv(U[N]);
    for (m = N; m >= 1; m--) IU[m - 1] = A186039_mm(IU[m], unit[m]);

    for (k = 0; 2 * k <= N; k++) {
        uint64_t val = V[N] - 2 * V[k] - V[N - 2 * k];
        uint64_t t;
        if (val >= A186039_K) continue;
        t = A186039_mm(U[N], A186039_mm(IU[k], IU[k]));
        t = A186039_mm(t, IU[N - 2 * k]);
        t = A186039_mm(t, pw3[val]);
        sum = A186039_addm(sum, t);
    }

    free(U); free(IU); free(V); free(unit);

    v = 0;
    if (sum == 0) v = A186039_K;
    else while (sum % 3 == 0) { sum /= 3; v++; }
    if ((uint64_t)v > (uint64_t)n) v = (int)n;
    return (v & 1) ? (seq_t)(-1) : (seq_t)1;
}
