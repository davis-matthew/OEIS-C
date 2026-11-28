/*
 * A356392  Expansion of e.g.f. ( Product_{k>0} (1+x^k)^(1/k) )^(1/(1-x)).
 * https://oeis.org/A356392
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 1; a(n) = Sum_{k=1..n} A356389(k) * binomial(n-1,k-1) *
 *            a(n-k)
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 11, u64 n <= 18, u128 n <= 31,
 *            big any n
 * Validated: full, pass, 441 terms through n = 440 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    int16_t *f = (int16_t *)calloc(N + 2, sizeof(int16_t));
    if (!f) abort();
    for (size_t d = 1; d <= N; ++d) {
        int t = 1;
        for (size_t m = d; m <= N; m += d, ++t) {
            if (t & 1) ++f[m]; else --f[m];
        }
    }
    seq_t *b = mem_new(seq_t, N + 2);
    seq_t *av = mem_new(seq_t, N + 2);
    seq_t *r = mem_new(seq_t, N + 2);
    /* b[k] = A356389(k) */
    if (N >= 1) {
        b[1] = (seq_t)1;
        seq_t fact = (seq_t)1;
        for (size_t i = 2; i <= N; ++i) {
            int fn = f[i];
            seq_t term = fact * (seq_t)(fn >= 0 ? fn : -fn);
            if (fn >= 0) b[i] = b[i - 1] * (seq_t)i + term;
            else b[i] = b[i - 1] * (seq_t)i - term;
            fact = fact * (seq_t)i;
        }
    }
    av[0] = (seq_t)1;
    r[0] = (seq_t)1;
    for (size_t m = 1; m <= N; ++m) {
        seq_t s = (seq_t)0;
        for (size_t k = 1; k <= m; ++k) {
            s += b[k] * r[k - 1] * av[m - k];
        }
        av[m] = s;
        for (size_t j = m; j >= 1; --j) r[j] += r[j - 1];
    }
    seq_t res = av[N];
    mem_free(b);
    mem_free(av);
    mem_free(r);
    free(f);
    return res;
}
