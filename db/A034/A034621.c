/*
 * A034621  Theta series of extremal 3-modular even lattice in dimension 22.
 * https://oeis.org/A034621
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   G.f.: t(x)^11 - 66*t(x)^5*d(x) = t(x)^5 * (t(x)^6 - 66*d(x)), t
 *            = g.f. of A004016 (t(0)=1, t(m)=6*Sum_{d|m} Kronecker(-3,d)), d
 *            = g.f. of A007332 = x*h(x)^2, h(x) = P(x)^3*P(x^3)^3 (Jacobi). F
 *            = t^5 and G = t^6 - 66*d are computed exactly in 128-bit
 *            integers; a(n) = Sum_{i=0..n} F(i)*G(n-i) is fo...
 * Range:     u8 n <= 1, u16 n <= 3, u32 n <= 10, u64 n <= 92, u128 n <= 7825,
 *            big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static __int128 *A034621_F = NULL;
static __int128 *A034621_G = NULL;
static size_t A034621_cap = 0;

static seq_t A034621_to_seq(__int128 v) {
    int neg = v < 0;
    unsigned __int128 u = neg ? (unsigned __int128)(-v) : (unsigned __int128)v;
    unsigned long long hi = (unsigned long long)(u >> 64);
    unsigned long long lo = (unsigned long long)(u & (unsigned __int128)0xFFFFFFFFFFFFFFFFULL);
    seq_t r = (seq_t)hi;
    r = r * (seq_t)4294967296ULL;
    r = r * (seq_t)4294967296ULL;
    r += (seq_t)lo;
    if (neg) r = (seq_t)0 - r;
    return r;
}

/* out[m] = sum p[m-k]*t[k] over nonzero t indices */
static void A034621_mul_sparse(const __int128 *p, const long long *t,
                               const size_t *nz, size_t nnz, __int128 *out, size_t L) {
    for (size_t m = 0; m < L; m++) out[m] = 0;
    for (size_t z = 0; z < nnz; z++) {
        size_t k = nz[z];
        __int128 c = (__int128)t[k];
        for (size_t i = 0; i + k < L; i++) out[i + k] += c * p[i];
    }
}

static void A034621_build(size_t L) {
    long long *t = (long long *)calloc(L, sizeof(long long));
    size_t *nz = (size_t *)malloc(L * sizeof(size_t));
    __int128 *t1 = (__int128 *)malloc(L * sizeof(__int128));
    __int128 *t2 = (__int128 *)malloc(L * sizeof(__int128));
    __int128 *t4 = (__int128 *)malloc(L * sizeof(__int128));
    __int128 *t5 = (__int128 *)malloc(L * sizeof(__int128));
    __int128 *t6 = (__int128 *)malloc(L * sizeof(__int128));
    long long *h = (long long *)calloc(L, sizeof(long long));
    size_t nnz = 0, i, j, k, m;

    t[0] = 1;
    for (i = 1; i < L; i++) {
        size_t r = i % 3;
        if (r == 0) continue;
        for (m = i; m < L; m += i) t[m] += (r == 1) ? 6 : -6;
    }
    for (i = 0; i < L; i++) {
        t1[i] = (__int128)t[i];
        if (t[i] != 0) nz[nnz++] = i;
    }
    A034621_mul_sparse(t1, t, nz, nnz, t2, L);
    for (m = 0; m < L; m++) t4[m] = 0;
    for (i = 0; i < L; i++) {
        if (t2[i] == 0) continue;
        for (j = 0; i + j < L; j++) t4[i + j] += t2[i] * t2[j];
    }
    A034621_mul_sparse(t4, t, nz, nnz, t5, L);
    A034621_mul_sparse(t5, t, nz, nnz, t6, L);

    for (j = 0; j * (j + 1) / 2 < L; j++) {
        size_t tj = j * (j + 1) / 2;
        for (k = 0; tj + 3 * (k * (k + 1) / 2) < L; k++) {
            size_t mm = tj + 3 * (k * (k + 1) / 2);
            long long c = (long long)(2 * j + 1) * (long long)(2 * k + 1);
            if ((j + k) & 1) h[mm] -= c; else h[mm] += c;
        }
    }

    free(A034621_F);
    free(A034621_G);
    A034621_F = (__int128 *)malloc(L * sizeof(__int128));
    A034621_G = (__int128 *)malloc(L * sizeof(__int128));
    for (m = 0; m < L; m++) {
        __int128 dm = 0;
        if (m >= 1) {
            size_t M = m - 1;
            for (i = 0; i <= M; i++) {
                if (h[i] == 0) continue;
                dm += (__int128)h[i] * (__int128)h[M - i];
            }
        }
        A034621_F[m] = t5[m];
        A034621_G[m] = t6[m] - (__int128)66 * dm;
    }
    A034621_cap = L;

    free(t); free(nz); free(t1); free(t2); free(t4); free(t5); free(t6); free(h);
}

seq_t a(idx_t n) {
    size_t need = (size_t)n + 1;
    if (A034621_cap < need) {
        size_t L = need;
        if (L < 2 * A034621_cap) L = 2 * A034621_cap;
        if (L < 64) L = 64;
        A034621_build(L);
    }
    seq_t s = 0;
    for (size_t i = 0; i <= (size_t)n; i++) {
        if (A034621_F[i] == 0) continue;
        __int128 g = A034621_G[(size_t)n - i];
        if (g == 0) continue;
        s += A034621_to_seq(A034621_F[i]) * A034621_to_seq(g);
    }
    return s;
}
