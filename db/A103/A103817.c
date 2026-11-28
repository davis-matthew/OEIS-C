/*
 * A103817  m values for A103966.
 * https://oeis.org/A103817
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = the gap m for which the count of solutions to
 *            p(k)-p(k-1)=m first reaches n (as in A103966); computed by sieve
 *            and search
 * Range:     u8 n <= 104, u16 n <= 104, u32 n <= 104, u64 n <= 104,
 *            u128 n <= 104, big any n
 * Validated: partial, pass, 104 terms through n = 104 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

static uint32_t *A103817_fm = NULL;
static size_t A103817_maxc = 0;
static size_t A103817_limit = 0;

static void A103817_rebuild(size_t limit)
{
    unsigned char *sv = (unsigned char *)calloc(limit + 1, 1);
    uint32_t *gc = (uint32_t *)calloc(limit + 1, sizeof(uint32_t));
    free(A103817_fm);
    A103817_fm = (uint32_t *)calloc(limit / 2 + 4, sizeof(uint32_t));
    A103817_maxc = 0;
    for (size_t i = 2; i * i <= limit; ++i)
        if (!sv[i])
            for (size_t j = i * i; j <= limit; j += i) sv[j] = 1;
    size_t prev = 2;
    for (size_t p = 3; p <= limit; ++p) {
        if (sv[p]) continue;
        size_t g = p - prev;
        prev = p;
        uint32_t c = ++gc[g];
        if (c > A103817_maxc) A103817_maxc = c;
        if (A103817_fm[c] == 0) A103817_fm[c] = (uint32_t)g;
    }
    free(sv);
    free(gc);
    A103817_limit = limit;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if (A103817_limit == 0) A103817_rebuild(1 << 16);
    while (A103817_maxc < (size_t)n)
        A103817_rebuild(A103817_limit * 2);
    return (seq_t)A103817_fm[(size_t)n];
}
