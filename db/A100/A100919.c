/*
 * A100919  Index of the first occurrence of n in A100798.
 * https://oeis.org/A100919
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = least k with A100798(k) = n; computed by simulating the
 *            greedy A100798 until n first appears
 * Range:     u8 n <= 41, u16 n <= 59, u32 n <= 59, u64 n <= 59, u128 n <= 59,
 *            big any n
 * Validated: partial, pass, 59 terms through n = 59 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    size_t sz = (size_t)n + 2;
    idx_t *counts  = (idx_t *)calloc(sz, sizeof(idx_t));
    idx_t *lastpos = (idx_t *)calloc(sz, sizeof(idx_t));
    if (counts == NULL || lastpos == NULL) exit(EXIT_FAILURE);

    idx_t result = 0;
    idx_t maxm = 0; /* largest value used so far */
    for (idx_t pos = 1; ; ++pos) {
        idx_t m;
        for (m = 1; ; ++m) {
            if (counts[m] < m &&
                (counts[m] == 0 || (pos - lastpos[m] - 1) >= m)) {
                break;
            }
        }
        ++counts[m];
        lastpos[m] = pos;
        if (m > maxm) maxm = m;
        if (m == n) { result = pos; break; }
    }
    free(counts);
    free(lastpos);
    return (seq_t)result;
}
