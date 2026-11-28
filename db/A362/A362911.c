/*
 * A362911  Expansion of e.g.f. 1/( 1 - (1 + x) * log(1 + x) ).
 * https://oeis.org/A362911
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} binomial(n,k) * l(k) * a(n-k), a(0) = 1,
 *            where l(1) = 1 and l(k) = (-1)^k * (k-2)! for k >= 2 (e.g.f.
 *            coefficients of (1+x)*log(1+x))
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 11, u64 n <= 19, u128 n <= 20,
 *            big any n
 * Validated: partial, pass, 21 terms through n = 20 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    size_t N = (size_t)n;
    seq_t *av = mem_new(seq_t, N + 1);
    seq_t *row = mem_new(seq_t, N + 2);
    seq_t *fact = mem_new(seq_t, N + 2); /* fact[j] = j! */
    fact[0] = 1;
    for (size_t j = 1; j <= N; j++) fact[j] = fact[j - 1] * (seq_t)j;
    av[0] = 1;
    row[0] = 1;
    for (size_t m = 1; m <= N; m++) {
        for (size_t j = m; j >= 1; j--) row[j] = row[j] + row[j - 1];
        seq_t pos = 0, neg = 0;
        for (size_t k = 1; k <= m; k++) {
            seq_t t;
            if (k == 1) {
                t = row[1] * av[m - 1];
                pos += t;
            } else {
                t = row[k] * fact[k - 2] * av[m - k];
                if (k % 2 == 0) pos += t;
                else neg += t;
            }
        }
        av[m] = pos - neg;
    }
    seq_t res = av[N];
    mem_free(av);
    mem_free(row);
    mem_free(fact);
    return res;
}
