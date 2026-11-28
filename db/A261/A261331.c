/*
 * A261331  Expansion of Product_{k>=1} (1+x^k)^(A000129(k)).
 * https://oeis.org/A261331
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = [x^n] Product_{k>=1} (1+x^k)^A000129(k), where each
 *            factor contributes Sum_{j>=0} binomial(A000129(k), j) * x^(j*k);
 *            the binomials are built multiplicatively with gcd reduction, so
 *            no intermediate value exceeds the final coefficients
 * Range:     u8 n <= 6, u16 n <= 12, u32 n <= 23, u64 n <= 46, u128 n <= 93,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   gcd, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/mem.h"
#include "../utils/gcd.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n, i, j, k, m;
    seq_t *P, *f, *C, res;

    if (N == 0) return 1;
    P = mem_new(seq_t, N + 2);
    f = mem_new(seq_t, N + 2);
    C = mem_new(seq_t, N + 2);

    P[0] = 0;
    P[1] = 1;
    for (i = 2; i <= N; i++) P[i] = 2 * P[i - 1] + P[i - 2];

    f[0] = 1;
    for (k = 1; k <= N; k++) {
        size_t J = N / k, jmax;
        seq_t p = P[k];
        C[0] = 1;
        jmax = 0;
        for (j = 1; j <= J; j++) {
            seq_t prev = C[j - 1], jj = (seq_t)j, g, t;
            if (prev == 0) break;
            g = gcd(prev, jj);
            t = (p - (seq_t)(j - 1)) / (jj / g);
            C[j] = (prev / g) * t;
            if (C[j] == 0) break;
            jmax = j;
        }
        for (m = N + 1; m-- > 0;) {
            seq_t s = f[m];
            for (j = 1; j <= jmax && j * k <= m; j++)
                s += C[j] * f[m - j * k];
            f[m] = s;
        }
    }
    res = f[N];
    mem_free(P);
    mem_free(f);
    mem_free(C);
    return res;
}
