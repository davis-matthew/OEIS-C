/*
 * A306699  Periods of A265165(k) mod n.
 * https://oeis.org/A306699
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least period of b(k) mod n, where b = A265165: b(k+2) =
 *            2k*b(k+1) - (k^2-k-1)*b(k), b(0)=1, b(1)=0. Computed by
 *            iterating the recurrence mod n, using the block map k -> k+n on
 *            pairs to reach the cycle, then taking the minimal period of one
 *            cycle
 * Range:     u8 n <= 16, u16 n <= 74, u32 n <= 74, u64 n <= 74, u128 n <= 74,
 *            big any n
 * Validated: partial, pass, 73 terms through n = 74 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static void A306699_block(uint64_t n, uint64_t *x, uint64_t *y) {
    uint64_t a = *x, b = *y;
    for (uint64_t kk = 0; kk < n; kk++) {
        uint64_t c = (kk * kk % n + 2 * n - kk - 1) % n;
        uint64_t t = (2 * kk % n * b % n + n - c * a % n) % n;
        a = b;
        b = t;
    }
    *x = a;
    *y = b;
}

seq_t a(idx_t n) {
    uint64_t N = (uint64_t)n;
    if (N < 2) return (seq_t)1;
    uint64_t x = 1 % N, y = 0;
    for (uint64_t j = 0; j <= N * N; j++) A306699_block(N, &x, &y);
    uint64_t sx = x, sy = y, L = 0;
    do {
        A306699_block(N, &x, &y);
        L++;
    } while (x != sx || y != sy);
    uint64_t T = N * L;
    uint32_t *arr = (uint32_t *)malloc(sizeof(uint32_t) * T);
    if (arr == NULL) return (seq_t)0;
    x = sx;
    y = sy;
    uint64_t i = 0;
    for (uint64_t j = 0; j < L; j++) {
        for (uint64_t kk = 0; kk < N; kk++) {
            arr[i++] = (uint32_t)x;
            uint64_t c = (kk * kk % N + 2 * N - kk - 1) % N;
            uint64_t t = (2 * kk % N * y % N + N - c * x % N) % N;
            x = y;
            y = t;
        }
    }
    uint64_t res = T;
    for (uint64_t p = 1; p <= T; p++) {
        if (T % p != 0) continue;
        int ok = 1;
        for (uint64_t q = 0; q + p < T; q++) {
            if (arr[q] != arr[q + p]) { ok = 0; break; }
        }
        if (ok) { res = p; break; }
    }
    free(arr);
    return (seq_t)res;
}
