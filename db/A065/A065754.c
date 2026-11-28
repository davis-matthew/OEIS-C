/*
 * A065754  Second column of A065748.
 * https://oeis.org/A065754
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = coefficient of X^1 in the Gandhi polynomial B(X,n+1),
 *            i.e. second column of A065748; computed via the recurrence of
 *            A065748 (row 1 = {1}; row i has 3i-2 coefficients)
 * Range:     u8 n <= 2, u16 n <= 3, u32 n <= 5, u64 n <= 8, u128 n <= 11,
 *            big any n
 * Validated: partial, pass, 11 terms through n = 11 (2026-11-21)
 * Helpers:   binomial, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include "../utils/binomial.h"
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t target = n + 1;               /* row index in A065748 */
    idx_t Lp = 1;
    seq_t *prev = mem_new(seq_t, 1);
    prev[0] = 1;
    for (idx_t i = 2; i <= target; ++i) {
        idx_t L = 3 * i - 2;
        seq_t *row = mem_new(seq_t, L);
        idx_t deg_prev = 3 + Lp;
        for (idx_t k = 0; k < L; ++k) {
            seq_t sum = 0;
            idx_t ms = k < 4 ? 4 : k;
            for (idx_t m = ms; m <= deg_prev; ++m) {
                sum += prev[m - 4] * binomial(m, k);
            }
            if (k >= 4) sum -= prev[k - 4];
            row[k] = sum;
        }
        mem_free(prev);
        prev = row;
        Lp = L;
    }
    seq_t res = prev[1];
    mem_free(prev);
    return res;
}
