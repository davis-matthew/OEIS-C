/*
 * A272616  Rectangular array, r(n,k), by antidiagonals: the interspersion
 *          associated with the fractal sequence A249727.
 * https://oeis.org/A272616
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl, easy
 * Formula:   r(n,k) = position of k-th occurrence of n in A249727 (blocks
 *            1..pi(m), m=2,3,...); a(N) reads r(n,k) by antidiagonals; r(n,k)
 *            = 1 + sum_{j=2}^{m-1} pi(j) + n - 1 with m = prime(n)+k-1
 *            (sieve)
 * Range:     u8 n <= 65, u16 n <= 65, u32 n <= 65, u64 n <= 65, u128 n <= 65,
 *            big any n
 * Validated: partial, pass, 65 terms through n = 65 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

seq_t a(idx_t N)
{
    idx_t d = 1;
    while (d * (d + 1) / 2 < N) ++d;
    idx_t i = N - d * (d - 1) / 2;
    idx_t n = i;
    idx_t k = d + 1 - i;

    idx_t L = 64;
    for (;;) {
        unsigned char *comp = (unsigned char *)calloc((size_t)L + 1, 1);
        for (idx_t p = 2; p * p <= L; ++p)
            if (!comp[p])
                for (idx_t q = p * p; q <= L; q += p) comp[q] = 1;
        idx_t cnt = 0, pn = 0;
        for (idx_t j = 2; j <= L; ++j)
            if (!comp[j]) { ++cnt; if (cnt == n) { pn = j; break; } }
        if (pn == 0) { free(comp); L *= 2; continue; }
        idx_t m = pn + k - 1;
        if (m > L) { free(comp); L = (m > 2 * L) ? m : 2 * L; continue; }
        seq_t start = 1;
        idx_t pi = 0;
        for (idx_t j = 2; j < m; ++j) {
            if (!comp[j]) ++pi;
            start += (seq_t)pi;
        }
        free(comp);
        return start + (seq_t)(n - 1);
    }
}
