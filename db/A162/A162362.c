/*
 * A162362  a(n) = A066186(n) - A004125(n).
 * https://oeis.org/A162362
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A066186(n) - A004125(n) = n*p(n) - Sum_{k=1..n} (n mod
 *            k), p = partition numbers
 * Range:     u8 n <= 8, u16 n <= 26, u32 n <= 38, u64 n <= 38, u128 n <= 38,
 *            big any n
 * Validated: partial, pass, 38 terms through n = 38 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t A162362_partition(idx_t n)
{
    seq_t *p = mem_new(seq_t, (size_t)n + 1);
    p[0] = (seq_t)1;
    for (idx_t m = 1; m <= n; ++m) {
        seq_t pos = 0, neg = 0;
        for (idx_t k = 1; ; ++k) {
            idx_t g1 = k * (3 * k - 1) / 2;
            if (g1 > m) break;
            if (k & 1) pos += p[m - g1]; else neg += p[m - g1];
            idx_t g2 = k * (3 * k + 1) / 2;
            if (g2 > m) continue;
            if (k & 1) pos += p[m - g2]; else neg += p[m - g2];
        }
        p[m] = pos - neg;
    }
    seq_t r = p[n];
    mem_free(p);
    return r;
}

seq_t a(idx_t n)
{
    seq_t s = (seq_t)n * A162362_partition(n);
    seq_t rem = 0;
    for (idx_t k = 1; k <= n; ++k)
        rem += (seq_t)(n % k);
    return s - rem;
}
