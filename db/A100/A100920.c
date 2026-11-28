/*
 * A100920  Index of the last occurrence of n in A100798.
 * https://oeis.org/A100920
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = index of the last occurrence of n in A100798; computed by
 *            simulating the greedy A100798 sequence until n has appeared n
 *            times
 * Range:     u8 n <= 14, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    size_t cap = (size_t)n + 64;
    idx_t *counts  = (idx_t *)calloc(cap, sizeof(idx_t));
    idx_t *lastpos = (idx_t *)calloc(cap, sizeof(idx_t));
    if (!counts || !lastpos) exit(EXIT_FAILURE);

    idx_t pos = 0;
    for (;;) {
        ++pos;
        for (idx_t m = 1; ; ++m) {
            if ((size_t)m + 1 >= cap) {
                size_t ncap = cap * 2;
                idx_t *nc = (idx_t *)realloc(counts, ncap * sizeof(idx_t));
                if (!nc) exit(EXIT_FAILURE);
                counts = nc;
                idx_t *nl = (idx_t *)realloc(lastpos, ncap * sizeof(idx_t));
                if (!nl) exit(EXIT_FAILURE);
                lastpos = nl;
                for (size_t i = cap; i < ncap; ++i) { counts[i] = 0; lastpos[i] = 0; }
                cap = ncap;
            }
            if (counts[m] < m &&
                (counts[m] == 0 || (pos - lastpos[m] - 1) >= m)) {
                ++counts[m];
                lastpos[m] = pos;
                if (m == n && counts[m] == n) {
                    free(counts);
                    free(lastpos);
                    return (seq_t)pos;
                }
                break;
            }
        }
    }
}
