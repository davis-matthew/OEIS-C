/*
 * A100937  Main diagonal of symmetric square array A100936.
 * https://oeis.org/A100937
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} C(n,k)^2*c(k), where c =
 *            1,2,5,12,30,76,194,... (the weights in the examples, A051163),
 *            c(n) = Sum_{k=0..n} C(n,k)*c(floor(k/2)), c(0) = 1
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 12, u64 n <= 20, u128 n <= 20,
 *            big any n
 * Validated: partial, pass, 21 terms through n = 20 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    seq_t *row = mem_new(seq_t, N + 2);
    seq_t *c = mem_new(seq_t, N + 2);
    size_t k, j;
    seq_t res;

    row[0] = 1;
    for (k = 0; k <= N; k++) {
        /* update Pascal row to row k */
        if (k > 0) {
            for (j = k; j >= 1; j--) {
                row[j] = row[j] + row[j - 1];
            }
        }
        /* c(k) = sum_j C(k,j) c(floor(j/2)) */
        if (k == 0) {
            c[0] = 1;
        } else {
            seq_t s = 0;
            for (j = 0; j <= k; j++) {
                s += row[j] * c[j / 2];
            }
            c[k] = s;
        }
    }

    res = 0;
    for (k = 0; k <= N; k++) {
        res += row[k] * row[k] * c[k];
    }

    mem_free(row);
    mem_free(c);
    return res;
}
