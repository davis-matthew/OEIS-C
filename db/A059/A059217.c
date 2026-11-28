/*
 * A059217  The array in A059216 read by antidiagonals in 'up' direction.
 * https://oeis.org/A059217
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn, tabl, nice
 * Formula:   antidiagonals (read upward) of the array of A059216, built
 *            diagonal by diagonal: each diagonal s=i+j starts with 1 and then
 *            adds prev + column sum (s even, going down) or prev + row sum (s
 *            odd, going up)
 * Range:     u8 n <= 21, u16 n <= 49, u32 n <= 105, u64 n <= 284,
 *            u128 n <= 741, big any n
 * Validated: full, pass, 1326 terms through n = 1326 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    idx_t k = 1, p = n;
    while (p > k) { p -= k; k++; }
    /* diagonal k has k cells; target cell is row i = k+1-p, column j = p */
    idx_t S = k + 1;
    idx_t target_i = S - p;
    seq_t *rowSum = mem_new(seq_t, (size_t)(k + 3));
    seq_t *colSum = mem_new(seq_t, (size_t)(k + 3));
    seq_t res = 0;
    for (idx_t s = 2; s <= S; ++s) {
        seq_t prev = 0;
        if ((s & 1) == 0) {
            for (idx_t i = 1; i <= s - 1; ++i) {
                idx_t j = s - i;
                seq_t val;
                if (i == 1) val = 1;
                else val = prev + colSum[j];
                prev = val;
                rowSum[i] += val;
                colSum[j] += val;
                if (s == S && i == target_i) res = val;
            }
        } else {
            for (idx_t i = s - 1; i >= 1; --i) {
                idx_t j = s - i;
                seq_t val;
                if (i == s - 1) val = 1;
                else val = prev + rowSum[i];
                prev = val;
                rowSum[i] += val;
                colSum[j] += val;
                if (s == S && i == target_i) res = val;
            }
        }
    }
    mem_free(rowSum);
    mem_free(colSum);
    return res;
}
