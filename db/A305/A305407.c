/*
 * A305407  Expansion of e.g.f. 1/(1 + log(1 - x)*exp(x)).
 * https://oeis.org/A305407
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 1; a(n) = Sum_{k=1..n} A002104(k) * binomial(n,k) *
 *            a(n-k), where A002104(k) = Sum_{m=0..k-1} A000522(m)
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 10, u64 n <= 16, u128 n <= 28,
 *            big any n
 * Validated: full, pass, 400 terms through n = 399 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/mem.h"

static seq_t A305407_a(idx_t n) {
    idx_t N = n + 1;
    seq_t *L = mem_new(seq_t, N + 1);
    seq_t *av = mem_new(seq_t, N + 1);
    seq_t *row = mem_new(seq_t, N + 2);
    seq_t e = 1;
    L[0] = 0;
    for (idx_t k = 1; k <= n; k++) {
        if (k - 1 > 0) e = e * (seq_t)(k - 1) + 1;
        L[k] = L[k - 1] + e;
    }
    av[0] = 1;
    row[0] = 1;
    for (idx_t m = 1; m <= n; m++) {
        for (idx_t j = m; j >= 1; j--) row[j] = row[j] + row[j - 1];
        seq_t s = 0;
        for (idx_t k = 1; k <= m; k++) {
            s += L[k] * row[k] * av[m - k];
        }
        av[m] = s;
    }
    seq_t r = av[n];
    mem_free(L);
    mem_free(av);
    mem_free(row);
    return r;
}

seq_t a(idx_t n) {
    return A305407_a(n);
}
