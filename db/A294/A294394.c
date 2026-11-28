/*
 * A294394  E.g.f.: exp(Sum_{n>=1} A000593(n) * x^n).
 * https://oeis.org/A294394
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 1, a(n) = Sum_{k=1..n} binomial(n-1,k-1) * k! *
 *            A000593(k) * a(n-k) (equivalent to a(n) = (n-1)! * Sum_{k=1..n}
 *            k*A000593(k)*a(n-k)/(n-k)!)
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 10, u64 n <= 17, u128 n <= 30,
 *            big any n
 * Validated: full, pass, 435 terms through n = 434 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t A000593_a(idx_t n) {
    idx_t m = n;
    while ((m & 1) == 0) {
        m >>= 1;
    }
    seq_t result = 0;
    for (idx_t d = 1; d <= m; ++d) {
        if (m % d == 0) {
            result += (seq_t)d;
            idx_t complement = m / d;
            if (d < complement) {
                result += (seq_t)complement;
            }
        }
        if (d > m / d) break;
    }
    return result;
}

seq_t a(idx_t n) {
    size_t N = (size_t)n;
    seq_t *av = mem_new(seq_t, N + 2);
    seq_t *w = mem_new(seq_t, N + 2);   /* w[k] = k! * A000593(k) */
    seq_t *row = mem_new(seq_t, N + 2); /* binomial row C(m-1, j) */
    seq_t fact = 1;
    for (size_t k = 1; k <= N; k++) {
        fact = fact * (seq_t)k;
        w[k] = fact * A000593_a((idx_t)k);
    }
    av[0] = 1;
    row[0] = 1;
    for (size_t m = 1; m <= N; m++) {
        seq_t s = 0;
        for (size_t k = 1; k <= m; k++) {
            s += row[k - 1] * w[k] * av[m - k];
        }
        av[m] = s;
        for (size_t j = m; j >= 1; j--) {
            row[j] = row[j] + row[j - 1];
        }
    }
    seq_t res = av[N];
    mem_free(av);
    mem_free(w);
    mem_free(row);
    return res;
}
