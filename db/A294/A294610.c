/*
 * A294610  Expansion of Product_{k>=1} 1/(1 - k*x^k)^(k^k).
 * https://oeis.org/A294610
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   G.f. Product_{k>=1} 1/(1 - k*x^k)^(k^k); expanded factor by
 *            factor: 1/(1 - k*x^k)^K = Sum_{j>=0} binomial(K+j-1, j) * k^j *
 *            x^(k*j), K = k^k. (Equivalent to a(0) = 1, a(n) = (1/n) *
 *            Sum_{k=1..n} A294608(k)*a(n-k).) All coefficients are
 *            nonnegative, so every intermediate is <= a(n)
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 9, u64 n <= 15, u128 n <= 26,
 *            big any n
 * Validated: full, pass, 386 terms through n = 385 (2026-11-26)
 * Helpers:   gcd, ipow, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/ipow.h"
#include "../utils/gcd.h"
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return 1;
    size_t N = (size_t)n;
    seq_t *f = mem_new(seq_t, N + 1);
    seq_t *c = mem_new(seq_t, N + 1);
    f[0] = 1;
    for (size_t k = 1; k <= N; ++k) {
        size_t J = N / k;
        seq_t K = ipow((seq_t)k, (seq_t)k);
        /* c[j] = binomial(K+j-1, j) * k^j */
        seq_t B = 1, kp = 1;
        c[0] = 1;
        for (size_t j = 1; j <= J; ++j) {
            seq_t num = K + (seq_t)(j - 1);
            seq_t den = (seq_t)j;
            seq_t g = gcd(num, den);
            seq_t an = num / g, bd = den / g;
            B = (B / bd) * an;
            kp *= (seq_t)k;
            c[j] = B * kp;
        }
        for (size_t m = N; m >= k; --m) {
            seq_t s = f[m];
            for (size_t j = 1; j * k <= m; ++j)
                s += c[j] * f[m - j * k];
            f[m] = s;
            if (m == k) break;
        }
    }
    seq_t r = f[N];
    mem_free(f);
    mem_free(c);
    return r;
}
