/*
 * A034650  Theta series of (putative) extremal 3-modular even lattice in
 *          dimension 80.
 * https://oeis.org/A034650
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   g.f. = t^40 - 240*t^34*d + 19440*t^28*d^2 - 611520*t^22*d^3 +
 *            6436080*t^16*d^4 - 14007168*t^10*d^5 - 907200*t^4*d^6, with t =
 *            g.f. of A004016 and d = g.f. of A007332; computed by truncated
 *            power-series arithmetic
 * Range:     u8 n <= 6, u16 n <= 6, u32 n <= 7, u64 n <= 12, u128 n <= 16,
 *            big any n
 * Validated: partial, pass, 17 terms through n = 16 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A34650_mul(const seq_t *x, const seq_t *y, size_t N) {
    seq_t *o = mem_new(seq_t, N);
    for (size_t k = 0; k < N; k++) {
        seq_t s = 0;
        for (size_t i = 0; i <= k; i++) s += x[i] * y[k - i];
        o[k] = s;
    }
    return o;
}

static seq_t A34650_chi3(uint64_t d) {
    uint64_t r = d % 3;
    if (r == 1) return 1;
    return 0;
}

static seq_t A34650_chi3n(uint64_t d) {
    uint64_t r = d % 3;
    if (r == 2) return 1;
    return 0;
}

static seq_t A34650_tcoef(uint64_t n) {
    if (n == 0) return 1;
    seq_t pos = 0, neg = 0;
    for (uint64_t d = 1; d * d <= n; d++) {
        if (n % d == 0) {
            uint64_t e = n / d;
            pos += A34650_chi3(d);
            neg += A34650_chi3n(d);
            if (e != d) {
                pos += A34650_chi3(e);
                neg += A34650_chi3n(e);
            }
        }
    }
    return (pos - neg) * 6;
}

seq_t a(idx_t n) {
    size_t N = (size_t)n + 1;
    seq_t *t = mem_new(seq_t, N);
    for (size_t i = 0; i < N; i++) t[i] = A34650_tcoef((uint64_t)i);

    /* h = P(x)^3 P(x^3)^3 */
    seq_t *h = mem_new(seq_t, N);
    for (size_t j = 0; j * (j + 1) / 2 < N; j++) {
        size_t tj = j * (j + 1) / 2;
        for (size_t k = 0; tj + 3 * (k * (k + 1) / 2) < N; k++) {
            size_t m = tj + 3 * (k * (k + 1) / 2);
            seq_t v = (seq_t)(2 * j + 1);
            v *= (seq_t)(2 * k + 1);
            if ((j + k) & 1) h[m] -= v;
            else h[m] += v;
        }
    }
    seq_t *d1 = mem_new(seq_t, N);
    for (size_t k = 1; k < N; k++) {
        seq_t s = 0;
        for (size_t i = 0; i <= k - 1; i++) s += h[i] * h[k - 1 - i];
        d1[k] = s;
    }
    mem_free(h);

    seq_t *dp[7];
    dp[1] = d1;
    for (int j = 2; j <= 6; j++) dp[j] = A34650_mul(dp[j - 1], d1, N);

    seq_t *t2 = A34650_mul(t, t, N);
    seq_t *t3 = A34650_mul(t2, t, N);
    seq_t *t4 = A34650_mul(t2, t2, N);
    seq_t *w = A34650_mul(t3, t3, N);

    /* Horner: S = c0; S = S*w + c_j d^j */
    seq_t *S = mem_new(seq_t, N);
    S[0] = 1;
    static const unsigned long long cm[7] = {1ULL, 240ULL, 19440ULL, 611520ULL,
                                             6436080ULL, 14007168ULL, 907200ULL};
    static const int neg[7] = {0, 1, 0, 1, 0, 1, 1};
    for (int j = 1; j <= 6; j++) {
        seq_t *S2 = A34650_mul(S, w, N);
        mem_free(S);
        S = S2;
        seq_t c = (seq_t)cm[j];
        for (size_t i = 0; i < N; i++) {
            seq_t v = c * dp[j][i];
            if (neg[j]) S[i] -= v;
            else S[i] += v;
        }
    }
    seq_t *F = A34650_mul(S, t4, N);
    seq_t res = F[N - 1];

    mem_free(F);
    mem_free(S);
    mem_free(w);
    mem_free(t4);
    mem_free(t3);
    mem_free(t2);
    for (int j = 1; j <= 6; j++) mem_free(dp[j]);
    mem_free(t);
    return res;
}
