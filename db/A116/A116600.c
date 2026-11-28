/*
 * A116600  a(n) = A011782(n) + A000219(n) - A000712(n).
 * https://oeis.org/A116600
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = A011782(n) + A000219(n) - A000712(n), where A011782(n) =
 *            1 if n=0 else 2^(n-1), A000219 = plane partitions (G.f.
 *            Product_{k>=1} 1/(1-x^k)^k), A000712(n) = Sum_{k=0..n}
 *            p(k)*p(n-k)
 * Range:     u8 n <= 9, u16 n <= 16, u32 n <= 32, u64 n <= 38, u128 n <= 38,
 *            big any n
 * Validated: partial, pass, 39 terms through n = 38 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

#define A116600_FIX 400

static seq_t a116600_F[A116600_FIX + 1];
static int a116600_Fdone = 0;

static uint64_t a116600_sigma2(uint64_t k)
{
    uint64_t s = 0, d;
    for (d = 1; d * d <= k; d++) {
        if (k % d == 0) {
            uint64_t e = k / d;
            s += d * d;
            if (e != d) s += e * e;
        }
    }
    return s;
}

static seq_t a116600_planes(idx_t n)
{
    if (n <= A116600_FIX) {
        if (!a116600_Fdone) {
            size_t j, r, k;
            for (j = 0; j <= A116600_FIX; j++) a116600_F[j] = 0;
            a116600_F[0] = 1;
            for (k = 1; k <= A116600_FIX; k++)
                for (r = 0; r < k; r++)
                    for (j = k; j <= A116600_FIX; j++)
                        a116600_F[j] += a116600_F[j - k];
            a116600_Fdone = 1;
        }
        return a116600_F[n];
    }
    size_t N = (size_t)n;
    seq_t *A = mem_new(seq_t, N + 1);
    uint64_t *S = (uint64_t *)malloc((N + 1) * sizeof(uint64_t));
    size_t m, k;
    for (k = 0; k <= N; k++) S[k] = a116600_sigma2((uint64_t)k);
    A[0] = 1;
    for (m = 1; m <= N; m++) {
        seq_t s = 0;
        for (k = 1; k <= m; k++) s += A[m - k] * (seq_t)S[k];
        A[m] = s / (seq_t)m;
    }
    seq_t r = A[N];
    mem_free(A);
    free(S);
    return r;
}

static seq_t a116600_pairs(idx_t n)
{
    size_t N = (size_t)n;
    seq_t *P = mem_new(seq_t, N + 1);
    size_t m, k;
    P[0] = 1;
    for (m = 1; m <= N; m++) {
        seq_t pos = 0, neg = 0;
        for (k = 1;; k++) {
            size_t g1 = k * (3 * k - 1) / 2;
            if (g1 > m) break;
            size_t g2 = g1 + k;
            seq_t t = P[m - g1];
            if (g2 <= m) t += P[m - g2];
            if (k & 1) pos += t; else neg += t;
        }
        P[m] = pos - neg;
    }
    seq_t res = 0;
    for (k = 0; k <= N; k++) res += P[k] * P[N - k];
    mem_free(P);
    return res;
}

seq_t a(idx_t n)
{
    seq_t pw = 1;
    for (idx_t i = 1; i < n; ++i) pw = pw * (seq_t)2;
    seq_t r = pw + a116600_planes(n);
    r = r - a116600_pairs(n);
    return r;
}
