/*
 * A034658  Theta series of (putative) extremal 3-modular even lattice in
 *          dimension 96.
 * https://oeis.org/A034658
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   G.f. = sum_{j=0..7} c_j*t^(48-6j)*d^j + c_8*d^8, with t = g.f.
 *            of A004016, d = g.f. of A007332, c =
 *            {1,-288,30240,-1411200,28576800,-210325248,372726144,-75271680,-7921605600};
 *            computed by truncated power-series arithmetic
 * Range:     u8 n <= 8, u16 n <= 8, u32 n <= 8, u64 n <= 12, u128 n <= 17,
 *            big any n
 * Validated: partial, pass, 18 terms through n = 17 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

typedef seq_t *poly_p;

static void A034658_mul(const seq_t *x, const seq_t *y, idx_t N, seq_t *out)
{
    for (idx_t k = 0; k <= N; k++) {
        seq_t s = 0;
        for (idx_t i = 0; i <= k; i++) s += x[i] * y[k - i];
        out[k] = s;
    }
}

seq_t a(idx_t n)
{
    idx_t N = n;
    size_t L = (size_t)N + 1;
    seq_t *t = mem_new(seq_t, L);
    seq_t *h = mem_new(seq_t, L);
    seq_t *d = mem_new(seq_t, L);
    seq_t *one = mem_new(seq_t, L);
    one[0] = 1;

    /* t: A004016 */
    {
        long long *s = (long long *)calloc(L, sizeof(long long));
        for (idx_t k = 1; k <= N; k++) {
            long long ch = (k % 3 == 1) ? 1 : ((k % 3 == 2) ? -1 : 0);
            if (ch == 0) continue;
            for (idx_t m = k; m <= N; m += k) s[m] += ch;
        }
        t[0] = 1;
        for (idx_t m = 1; m <= N; m++) {
            seq_t v = (seq_t)(long long)s[m];
            t[m] = v * 6;
        }
        free(s);
    }

    /* h = P(x)^3 P(x^3)^3 ; d = x*h^2 */
    for (idx_t j = 0; j * (j + 1) / 2 <= N; j++) {
        idx_t tj = j * (j + 1) / 2;
        for (idx_t k = 0; tj + 3 * (k * (k + 1) / 2) <= N; k++) {
            idx_t m = tj + 3 * (k * (k + 1) / 2);
            unsigned long long tv = (unsigned long long)(2 * j + 1) * (unsigned long long)(2 * k + 1);
            seq_t v = (seq_t)tv;
            if ((j + k) & 1) h[m] -= v;
            else h[m] += v;
        }
    }
    d[0] = 0;
    for (idx_t m = 1; m <= N; m++) {
        idx_t q = m - 1;
        seq_t s = 0;
        for (idx_t i = 0; i <= q; i++) s += h[i] * h[q - i];
        d[m] = s;
    }

    /* T = t^6 */
    seq_t *tmp = mem_new(seq_t, L);
    seq_t *t2 = mem_new(seq_t, L);
    seq_t *T = mem_new(seq_t, L);
    A034658_mul(t, t, N, t2);
    A034658_mul(t2, t, N, tmp);      /* t^3 */
    A034658_mul(tmp, tmp, N, T);     /* t^6 */

    seq_t *Tp[9];
    seq_t *dp[9];
    Tp[0] = one;
    dp[0] = one;
    Tp[1] = T;
    dp[1] = d;
    for (int k = 2; k <= 8; k++) {
        Tp[k] = mem_new(seq_t, L);
        A034658_mul(Tp[k - 1], T, N, Tp[k]);
        dp[k] = mem_new(seq_t, L);
        A034658_mul(dp[k - 1], d, N, dp[k]);
    }

    static const unsigned long long cm[9] = {
        1ULL, 288ULL, 30240ULL, 1411200ULL, 28576800ULL,
        210325248ULL, 372726144ULL, 75271680ULL, 7921605600ULL
    };
    static const int neg[9] = {0, 1, 0, 1, 0, 1, 0, 1, 1};

    seq_t res = 0;
    for (int j = 0; j <= 8; j++) {
        seq_t coef = 0;
        const seq_t *A = Tp[8 - j > 8 ? 8 : (8 - j)];
        if (j == 8) A = one;
        const seq_t *B = dp[j];
        for (idx_t i = 0; i <= N; i++) coef += A[i] * B[N - i];
        coef *= (seq_t)cm[j];
        if (neg[j]) res -= coef;
        else res += coef;
    }

    for (int k = 2; k <= 8; k++) {
        mem_free(Tp[k]);
        mem_free(dp[k]);
    }
    mem_free(t);
    mem_free(h);
    mem_free(d);
    mem_free(one);
    mem_free(tmp);
    mem_free(t2);
    mem_free(T);
    return res;
}
