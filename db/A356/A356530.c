/*
 * A356530  Expansion of e.g.f. Product_{k>0} 1/(1 - (k * x)^k)^(1/k^k).
 * https://oeis.org/A356530
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 1; a(n) = Sum_{k=1..n} A356529(k) * binomial(n-1,k-1) *
 *            a(n-k), where A356529(k) = (k-1)! * Sum_{d|k} d^(k-d+1)
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 9, u64 n <= 15, u128 n <= 18,
 *            big any n
 * Validated: partial, pass, 19 terms through n = 18 (2026-11-21)
 * Helpers:   ipow, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/ipow.h"
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return 1;
    seq_t *A = mem_new(seq_t, (size_t)n + 1);
    seq_t *r = mem_new(seq_t, (size_t)n + 1);
    seq_t fact = 1; /* (k-1)! */
    for (idx_t k = 1; k <= n; ++k) {
        if (k > 1) fact *= (seq_t)(k - 1);
        seq_t sum = 0;
        for (idx_t d = 1; d <= k; ++d) {
            if (k % d == 0)
                sum += ipow((seq_t)d, (seq_t)(k - d + 1));
        }
        A[k] = fact * sum;
    }
    r[0] = 1;
    for (idx_t m = 1; m <= m + 0 && m <= n; ++m) {
        seq_t s = 0;
        seq_t c = 1; /* C(m-1, k-1) */
        for (idx_t k = 1; k <= m; ++k) {
            s += A[k] * c * r[m - k];
            c = c * (seq_t)(m - k) / (seq_t)k;
        }
        r[m] = s;
    }
    seq_t res = r[n];
    mem_free(A);
    mem_free(r);
    return res;
}
