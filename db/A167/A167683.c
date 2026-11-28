/*
 * A167683  Hankel transform of A007325.
 * https://oeis.org/A167683
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = det( A007325(i+j) )_{0<=i,j<=n}, the Hankel determinant
 *            of A007325, where A007325 has g.f. N(x)/D(x), N(x) = Sum_{k in
 *            Z} (-1)^k x^(k*(5k+3)/2), D(x) = Sum_{k in Z} (-1)^k
 *            x^(k*(5k+1)/2). The determinant is found by Gaussian elimination
 *            modulo the prime 2^61-1 and lifted to the symmetric r...
 * Range:     i8 n <= 103, i16 n <= 103, i32 n <= 103, i64 n <= 103,
 *            i128 n <= 103, big any n
 * Validated: partial, pass, 104 terms through n = 103 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

#define A167683_P 2305843009213693951ULL

static uint64_t A167683_mul(uint64_t x, uint64_t y) {
    return (uint64_t)(((unsigned __int128)x * y) % A167683_P);
}

static uint64_t A167683_pow(uint64_t b, uint64_t e) {
    uint64_t r = 1;
    b %= A167683_P;
    while (e) {
        if (e & 1) r = A167683_mul(r, b);
        b = A167683_mul(b, b);
        e >>= 1;
    }
    return r;
}

/* coefficients of A007325 modulo P, indices 0..m */
static uint64_t *A167683_series(long long m) {
    int *nc = (int *)calloc((size_t)m + 1, sizeof(int));
    long long cap = 64, cnt = 0, k;
    long long *de = (long long *)malloc(sizeof(long long) * (size_t)cap);
    int *ds = (int *)malloc(sizeof(int) * (size_t)cap);
    for (k = 0;; k++) {
        long long e1 = k * (5 * k + 3) / 2;
        long long e2 = k * (5 * k - 3) / 2;
        int s = (k % 2 == 0) ? 1 : -1;
        if (e1 > m && e2 > m) break;
        if (e1 <= m) nc[e1] += s;
        if (k > 0 && e2 <= m) nc[e2] += s;
    }
    for (k = 1;; k++) {
        long long e1 = k * (5 * k + 1) / 2;
        long long e2 = k * (5 * k - 1) / 2;
        int s = (k % 2 == 0) ? 1 : -1;
        if (e2 > m) break;
        if (cnt + 2 > cap) {
            cap *= 2;
            de = (long long *)realloc(de, sizeof(long long) * (size_t)cap);
            ds = (int *)realloc(ds, sizeof(int) * (size_t)cap);
        }
        de[cnt] = e2; ds[cnt] = s; cnt++;
        if (e1 <= m) { de[cnt] = e1; ds[cnt] = s; cnt++; }
    }
    uint64_t *c = (uint64_t *)malloc(sizeof(uint64_t) * (size_t)(m + 1));
    for (long long t = 0; t <= m; t++) {
        uint64_t v;
        if (nc[t] >= 0) v = (uint64_t)nc[t] % A167683_P;
        else v = A167683_P - ((uint64_t)(-nc[t]) % A167683_P);
        if (v == A167683_P) v = 0;
        for (long long j = 0; j < cnt; j++) {
            long long e = de[j];
            if (e > t) continue;
            uint64_t w = c[t - e];
            if (ds[j] > 0) v = (v >= w) ? v - w : v + (A167683_P - w);
            else { v += w; if (v >= A167683_P) v -= A167683_P; }
        }
        c[t] = v;
    }
    free(nc); free(de); free(ds);
    return c;
}

seq_t a(idx_t n) {
    long long N = (long long)n + 1;
    uint64_t *b = A167683_series(2 * N - 2);
    uint64_t *M = (uint64_t *)malloc(sizeof(uint64_t) * (size_t)(N * N));
    for (long long i = 0; i < N; i++)
        for (long long j = 0; j < N; j++)
            M[i * N + j] = b[i + j];
    uint64_t det = 1;
    bool zero = false;
    for (long long k = 0; k < N; k++) {
        long long p = -1;
        for (long long i = k; i < N; i++)
            if (M[i * N + k] != 0) { p = i; break; }
        if (p < 0) { zero = true; break; }
        if (p != k) {
            for (long long j = 0; j < N; j++) {
                uint64_t t = M[k * N + j];
                M[k * N + j] = M[p * N + j];
                M[p * N + j] = t;
            }
            det = (det == 0) ? 0 : A167683_P - det;
        }
        uint64_t piv = M[k * N + k];
        det = A167683_mul(det, piv);
        uint64_t inv = A167683_pow(piv, A167683_P - 2);
        for (long long i = k + 1; i < N; i++) {
            uint64_t f = M[i * N + k];
            if (f == 0) continue;
            f = A167683_mul(f, inv);
            for (long long j = k; j < N; j++) {
                uint64_t s = A167683_mul(f, M[k * N + j]);
                uint64_t v = M[i * N + j];
                M[i * N + j] = (v >= s) ? v - s : v + (A167683_P - s);
            }
        }
    }
    free(M);
    free(b);
    if (zero || det == 0) return (seq_t)0;
    if (det > A167683_P / 2) {
        uint64_t m = A167683_P - det;
        return -(seq_t)m;
    }
    return (seq_t)det;
}
