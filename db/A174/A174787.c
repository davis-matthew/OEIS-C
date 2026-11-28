/*
 * A174787  Cumulative sums of A174725.
 * https://oeis.org/A174787
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} A174725(k), where A174725(k) = mu(k) +
 *            Sum_{d|k, d<k} A174725(d), A174725(1) = 1 (divisor-sieve
 *            computation)
 * Range:     u8 n <= 65, u16 n <= 65, u32 n <= 65, u64 n <= 65, u128 n <= 65,
 *            big any n
 * Validated: partial, pass, 65 terms through n = 65 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    static seq_t *S = NULL;
    static size_t cap = 0;
    if (n == 0) return 0;
    if ((size_t)n > cap) {
        size_t m = (size_t)n;
        if (m < 2 * cap) m = 2 * cap;
        if (m < 64) m = 64;
        int *mu = (int *)malloc((m + 1) * sizeof(int));
        bool *comp = (bool *)malloc((m + 1) * sizeof(bool));
        seq_t *acc = mem_new(seq_t, m + 1);
        seq_t *newS = mem_new(seq_t, m + 1);
        for (size_t i = 0; i <= m; ++i) { mu[i] = 1; comp[i] = false; }
        for (size_t p = 2; p <= m; ++p) {
            if (comp[p]) continue;
            for (size_t j = p; j <= m; j += p) {
                if (j > p) comp[j] = true;
                mu[j] = -mu[j];
            }
            if (p <= m / p) {
                size_t pp = p * p;
                for (size_t j = pp; j <= m; j += pp) mu[j] = 0;
            }
        }
        seq_t run = 0;
        for (size_t d = 1; d <= m; ++d) {
            seq_t f;
            if (d == 1) f = 1;
            else if (mu[d] == 1) f = acc[d] + 1;
            else if (mu[d] == 0) f = acc[d];
            else f = acc[d] - 1;
            for (size_t j = 2 * d; j <= m; j += d) acc[j] += f;
            run += f;
            newS[d] = run;
        }
        free(mu);
        free(comp);
        mem_free(acc);
        if (S) mem_free(S);
        S = newS;
        cap = m;
    }
    return S[(size_t)n];
}
