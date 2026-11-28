/*
 * A137918  Array read by columns: T(n,m) = number of unlabeled graphs with n
 *          vertices and m unicyclic components.
 * https://oeis.org/A137918
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   T(m,n) = [x^n y^m] prod_{k>=3} (1 - y x^k)^(-A001429(k)), with
 *            A001429 = connected unicyclic graphs (dihedral necklaces of
 *            rooted trees); a(N) lists column n top to bottom, column n has
 *            floor(n/3) entries
 * Range:     u8 n <= 9, u16 n <= 28, u32 n <= 86, u64 n <= 86, u128 n <= 86,
 *            big any n
 * Validated: full, pass, 84 terms through n = 86 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *F_cache = 0;
static int F_N = 0;

static int phi_small(int n) {
    int r = n, m = n;
    for (int p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            while (m % p == 0) m /= p;
            r -= r / p;
        }
    }
    if (m > 1) r -= r / m;
    return r;
}

static seq_t *poly_mul(const seq_t *a, const seq_t *b, int N) {
    seq_t *res = mem_new(seq_t, N + 1);
    for (int i = 0; i <= N; i++) {
        if (a[i] == 0) continue;
        for (int j = 0; i + j <= N; j++) {
            if (b[j] == 0) continue;
            res[i + j] += a[i] * b[j];
        }
    }
    return res;
}

static seq_t *poly_pow(const seq_t *base, int e, int N) {
    seq_t *result = mem_new(seq_t, N + 1);
    result[0] = 1;
    seq_t *b = mem_new(seq_t, N + 1);
    for (int i = 0; i <= N; i++) b[i] = base[i];
    while (e > 0) {
        if (e & 1) {
            seq_t *t = poly_mul(result, b, N);
            mem_free(result);
            result = t;
        }
        e >>= 1;
        if (e > 0) {
            seq_t *t = poly_mul(b, b, N);
            mem_free(b);
            b = t;
        }
    }
    mem_free(b);
    return result;
}

static seq_t *poly_sub(const seq_t *r, int d, int N) {
    seq_t *res = mem_new(seq_t, N + 1);
    for (int k = 1; k * d <= N; k++) res[k * d] = r[k];
    return res;
}

static void build_F(int N) {
    seq_t *r = mem_new(seq_t, N + 2);
    seq_t *g = mem_new(seq_t, N + 2);
    r[1] = 1;
    for (int n = 1; n <= N - 1; n++) {
        seq_t gs = 0;
        for (int d = 1; d <= n; d++)
            if (n % d == 0) gs += (seq_t)d * r[d];
        g[n] = gs;
        seq_t s = 0;
        for (int k = 1; k <= n; k++) s += g[k] * r[n - k + 1];
        r[n + 1] = s / (seq_t)n;
    }
    mem_free(g);
    seq_t *R1 = mem_new(seq_t, N + 1);
    for (int i = 1; i <= N; i++) R1[i] = r[i];
    mem_free(r);
    seq_t *R2 = poly_sub(R1, 2, N);
    seq_t *F = mem_new(seq_t, N + 1);
    for (int c = 3; c <= N; c++) {
        seq_t *S = mem_new(seq_t, N + 1);
        for (int d = 1; d <= c; d++) {
            if (c % d != 0) continue;
            seq_t *Rd;
            if (d == 1) Rd = poly_sub(R1, 1, N);
            else Rd = poly_sub(R1, d, N);
            seq_t *P = poly_pow(Rd, c / d, N);
            seq_t ph = (seq_t)phi_small(d);
            for (int i = 0; i <= N; i++) S[i] += ph * P[i];
            mem_free(P);
            mem_free(Rd);
        }
        if (c % 2 == 1) {
            seq_t *P = poly_pow(R2, (c - 1) / 2, N);
            seq_t *Q = poly_mul(R1, P, N);
            for (int i = 0; i <= N; i++) S[i] += (seq_t)c * Q[i];
            mem_free(P);
            mem_free(Q);
        } else {
            seq_t *P = poly_pow(R2, (c - 2) / 2, N);
            seq_t *R12 = poly_mul(R1, R1, N);
            seq_t *Q = poly_mul(R12, P, N);
            for (int i = 0; i <= N; i++) S[i] += (seq_t)(c / 2) * Q[i];
            mem_free(P);
            mem_free(R12);
            mem_free(Q);
            seq_t *P2 = poly_pow(R2, c / 2, N);
            for (int i = 0; i <= N; i++) S[i] += (seq_t)(c / 2) * P2[i];
            mem_free(P2);
        }
        for (int k = c; k <= N; k++) F[k] += S[k] / (seq_t)(2 * c);
        mem_free(S);
    }
    mem_free(R1);
    mem_free(R2);
    if (F_cache) mem_free(F_cache);
    F_cache = F;
    F_N = N;
}

seq_t a(idx_t N) {
    int n = 3;
    long long idx = (long long)(N - 3);
    for (;;) {
        long long len = n / 3;
        if (idx < len) break;
        idx -= len;
        n++;
    }
    int M = (int)idx + 1;
    if (n > F_N) {
        int want = 2 * F_N;
        if (want < n) want = n;
        if (want < 32) want = 32;
        build_F(want);
    }
    int maxm = n / 3;
    int W = n + 1;
    seq_t *T = mem_new(seq_t, (maxm + 1) * W);
    T[0] = 1;
    for (int k = 3; k <= n; k++) {
        seq_t f = F_cache[k];
        if (f == 0) continue;
        int maxj = n / k;
        seq_t *w = mem_new(seq_t, maxj + 2);
        w[0] = 1;
        for (int j = 1; j <= maxj; j++)
            w[j] = w[j - 1] * (f + (seq_t)(j - 1)) / (seq_t)j;
        for (int m = maxm; m >= 1; m--) {
            for (int v = n; v >= k; v--) {
                seq_t add = 0;
                for (int j = 1; j <= m && j * k <= v; j++) {
                    seq_t o = T[(m - j) * W + (v - j * k)];
                    if (o == 0) continue;
                    add += o * w[j];
                }
                T[m * W + v] += add;
            }
        }
        mem_free(w);
    }
    seq_t res = T[M * W + n];
    mem_free(T);
    return res;
}
