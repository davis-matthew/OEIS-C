/*
 * A356460  Expansion of e.g.f. Product_{k>0} B(x^k)^k where B(x) =
 *          exp(exp(x)-1) = e.g.f. of Bell numbers.
 * https://oeis.org/A356460
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 1; a(n) = Sum_{k=1..n} A354863(k) * binomial(n-1,k-1) *
 *            a(n-k), where A354863(k) = k! * Sum_{d|k} (k/d)/d!
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 10, u64 n <= 17, u128 n <= 19,
 *            big any n
 * Validated: partial, pass, 20 terms through n = 19 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t A356460_c(idx_t k)
{
    seq_t res = 0;
    for (idx_t d = 1; d <= k; ++d) {
        if (k % d != 0) continue;
        seq_t t = 1;
        for (idx_t i = d + 1; i <= k; ++i) t *= (seq_t)i;  /* k!/d! */
        t *= (seq_t)(k / d);
        res += t;
    }
    return res;
}

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    seq_t *c = mem_new(seq_t, N + 2);
    seq_t *av = mem_new(seq_t, N + 2);
    seq_t *row = mem_new(seq_t, N + 2);
    for (size_t k = 1; k <= N; ++k) c[k] = A356460_c((idx_t)k);
    av[0] = 1;
    row[0] = 1;
    for (size_t m = 1; m <= N; ++m) {
        seq_t s = 0;
        for (size_t k = 1; k <= m; ++k)
            s += c[k] * row[k - 1] * av[m - k];
        av[m] = s;
        for (size_t j = m; j >= 1; --j) row[j] += row[j - 1];
    }
    seq_t r = av[N];
    mem_free(c);
    mem_free(av);
    mem_free(row);
    return r;
}
