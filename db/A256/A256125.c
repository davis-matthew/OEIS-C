/*
 * A256125  Coefficients in asymptotic expansion of sequence A077365.
 * https://oeis.org/A256125
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0)=1; for k>=1, a(k) = Sum_{j=1..k} A077365(j) *
 *            Stirling2(k-1, j-1) (from A077365(n)/n! ~ Sum_j
 *            A077365(j)/(n(n-1)...(n-j+1)))
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 11, u64 n <= 18, u128 n <= 31,
 *            big any n
 * Validated: full, pass, 51 terms through n = 50 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return 1;
    size_t K = (size_t)n;

    /* dp[j] = A077365(j) for j = 0..n */
    seq_t *dp = mem_new(seq_t, K + 1);
    if (dp == NULL) return 0;
    dp[0] = 1;
    seq_t fact = 1;
    for (size_t m = 1; m <= K; ++m) {
        fact = fact * (seq_t)m;
        for (size_t j = m; j <= K; ++j) {
            dp[j] = dp[j] + dp[j - m] * fact;
        }
    }

    /* st[i] = Stirling2(r, i), built row by row up to r = n-1 */
    seq_t *st = mem_new(seq_t, K + 1);
    if (st == NULL) { mem_free(dp); return 0; }
    st[0] = 1;                          /* row r = 0 */
    for (size_t r = 1; r + 1 <= K; ++r) {
        for (size_t i = r; i >= 1; --i) {
            st[i] = st[i] * (seq_t)i + st[i - 1];
        }
        st[0] = 0;
    }

    seq_t result = 0;
    for (size_t j = 1; j <= K; ++j) {
        result = result + dp[j] * st[j - 1];
    }

    mem_free(st);
    mem_free(dp);
    return result;
}
