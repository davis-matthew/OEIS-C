/*
 * A255395  Number of distinct terms in row n of A255313.
 * https://oeis.org/A255395
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of distinct values among the adjacent-pair sums of
 *            row n+1 of A088643, i.e. the distinct terms in row n of A255313;
 *            computed by the greedy search (start at m = n+1, repeatedly take
 *            the largest unused j < m with prev+j prime)
 * Range:     u8 n <= 915, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    size_t m = (size_t)n + 1;
    size_t lim = m * 2 + 2;
    unsigned char *comp = (unsigned char *)calloc(lim + 1, 1);
    unsigned char *used = (unsigned char *)calloc(m + 1, 1);
    unsigned char *seen = (unsigned char *)calloc(lim + 1, 1);
    if (!comp || !used || !seen) exit(1);
    comp[0] = 1;
    comp[1] = 1;
    for (size_t i = 2; i * i <= lim; ++i)
        if (!comp[i])
            for (size_t j = i * i; j <= lim; j += i) comp[j] = 1;

    size_t count = 0;
    size_t prev = m;
    for (;;) {
        size_t cand = 0;
        for (size_t j = m - 1; j >= 1; --j) {
            if (!used[j] && !comp[prev + j]) { cand = j; break; }
        }
        if (cand == 0) break;
        used[cand] = 1;
        size_t s = prev + cand;
        if (!seen[s]) { seen[s] = 1; ++count; }
        prev = cand;
    }
    free(comp);
    free(used);
    free(seen);
    return (seq_t)count;
}
