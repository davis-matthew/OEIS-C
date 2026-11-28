/*
 * A375951  Expansion of e.g.f. 1 / (1 + 3 * log(1 - x))^(5/3).
 * https://oeis.org/A375951
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} |Stirling1(n,k)| * Product_{j=1..k} (3*j+2)
 *            [= (1/2)*Sum_{k=0..n} A008544(k+1)*|Stirling1(n,k)|]
 * Range:     u8 n <= 2, u16 n <= 4, u32 n <= 8, u64 n <= 13, u128 n <= 17,
 *            big any n
 * Validated: partial, pass, 18 terms through n = 17 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    seq_t *c = mem_new(seq_t, (size_t)n + 1);
    c[0] = 1;
    for (idx_t m = 0; m < n; ++m) {
        /* row m -> row m+1: c(m+1,k) = m*c(m,k) + c(m,k-1) */
        for (idx_t k = m + 1; k >= 1; --k) {
            seq_t prev = c[k - 1];
            seq_t cur = (k <= m) ? c[k] : (seq_t)0;
            c[k] = (seq_t)m * cur + prev;
        }
        c[0] = 0;
    }
    seq_t res = 0;
    seq_t p = 1;
    for (idx_t k = 0; k <= n; ++k) {
        if (k > 0) p *= (seq_t)(3 * k + 2);
        res += c[k] * p;
    }
    mem_free(c);
    return res;
}
