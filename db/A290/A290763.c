/*
 * A290763  Number of minimal edge covers in the n-sun graph.
 * https://oeis.org/A290763
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=0..n/2} Sum_{j=i..n/2}
 *            binomial(j,i)*A053530(i)*(2*binomial(n,2*j)*(n-j)^(j-i) +
 *            Sum_{k=1..(n-2*j)/3}
 *            n*binomial(j+k-1,j)*binomial(n-k-1,2*k+2*j-1)*(n-2*k-j)^(j-i)/k)
 * Range:     u8 n <= 5, u16 n <= 8, u32 n <= 15, u64 n <= 27, u128 n <= 47,
 *            big any n
 * Validated: full, pass, 198 terms through n = 200 (2026-11-26)
 * Helpers:   gcd, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"
#include "../utils/gcd.h"

seq_t a(idx_t n)
{
    idx_t N = n;
    idx_t W = N + 1;
    idx_t m = N / 2;
    seq_t *C = mem_new(seq_t, W * W);
    for (idx_t r = 0; r <= N; ++r) {
        C[r * W] = 1;
        for (idx_t c = 1; c <= r; ++c)
            C[r * W + c] = C[(r - 1) * W + c - 1] + (c <= r - 1 ? C[(r - 1) * W + c] : (seq_t)0);
    }
#define BIN(r, c) (((c) > (r)) ? (seq_t)0 : C[(r) * W + (c)])

    /* A053530(0..m) */
    seq_t *w = mem_new(seq_t, m + 2);
    w[0] = 1;
    if (m >= 1) w[1] = 0;
    for (idx_t t = 2; t <= m; ++t) {
        seq_t sum = 0;
        for (idx_t s = 1; s <= t - 1; ++s) {
            seq_t wt = (s + 1 == 2) ? (seq_t)1 : (seq_t)(s + 1);
            sum += BIN(t - 1, s) * wt * w[t - s - 1];
        }
        w[t] = sum;
    }

    idx_t Kmax = N / 3 + 1;
    seq_t *T = mem_new(seq_t, Kmax + 1);
    seq_t *kd = mem_new(seq_t, Kmax + 1);
    seq_t *pw = mem_new(seq_t, Kmax + 1);
    seq_t *bs = mem_new(seq_t, Kmax + 1);

    seq_t total = 0;
    for (idx_t j = 0; j <= m; ++j) {
        idx_t K = (N - 2 * j) / 3;
        for (idx_t k = 1; k <= K; ++k) {
            idx_t c2 = 2 * k + 2 * j - 1;
            seq_t t = (seq_t)N;
            seq_t d = (seq_t)k;
            seq_t f;
            f = gcd(d, t); d /= f; t /= f;
            seq_t c1 = BIN(j + k - 1, j);
            f = gcd(d, c1); if (f > 1) { d /= f; c1 /= f; }
            seq_t cc2 = (c2 <= N) ? BIN(N - k - 1, c2) : (seq_t)0;
            f = gcd(d, cc2); if (f > 1) { d /= f; cc2 /= f; }
            T[k] = t * c1 * cc2;
            kd[k] = d;
            pw[k] = 1;
            bs[k] = (seq_t)(N - 2 * k - j);
        }
        seq_t base = (seq_t)(N - j);
        seq_t pwA = 1;
        seq_t cn = 2 * BIN(N, 2 * j);
        for (idx_t e = 0; e <= j; ++e) {
            idx_t i = j - e;
            seq_t S = cn * pwA;
            for (idx_t k = 1; k <= K; ++k) {
                S += (T[k] * pw[k]) / kd[k];
                pw[k] *= bs[k];
            }
            pwA *= base;
            total += BIN(j, i) * w[i] * S;
        }
    }
#undef BIN
    mem_free(C); mem_free(w); mem_free(T); mem_free(kd); mem_free(pw); mem_free(bs);
    return total;
}
