/*
 * A175091  Numbers k such that A074753(k) == (2,4) (mod 6).
 * https://oeis.org/A175091
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k such that A074753(k) mod 6 is 2 or 4, where
 *            A074753(k) = #{m : sigma(m) < k}; computed by a sieve of sigma
 *            with doubling limit
 * Range:     u8 n <= 60, u16 n <= 60, u32 n <= 60, u64 n <= 60, u128 n <= 60,
 *            big any n
 * Validated: partial, pass, 60 terms through n = 60 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static idx_t *A175091_terms = NULL;
static idx_t A175091_cnt = 0;
static idx_t A175091_limit = 0;

static void A175091_build(idx_t L)
{
    uint64_t *sg = (uint64_t *)calloc((size_t)L + 1, sizeof(uint64_t));
    uint32_t *hist = (uint32_t *)calloc((size_t)L + 1, sizeof(uint32_t));
    idx_t *t = (idx_t *)malloc(sizeof(idx_t) * ((size_t)L + 1));
    if (!sg || !hist || !t) {
        free(sg); free(hist); free(t);
        return;
    }
    for (idx_t i = 1; i <= L; ++i)
        for (idx_t j = i; j <= L; j += i)
            sg[j] += i;
    for (idx_t m = 1; m <= L; ++m)
        if (sg[m] <= L)
            hist[sg[m]]++;
    idx_t c = 0, cnt = 0;
    for (idx_t k = 1; k <= L; ++k) {
        /* c = #{m : sigma(m) < k} */
        c += hist[k - 1];
        idx_t r = c % 6;
        if (r == 2 || r == 4)
            t[cnt++] = k;
    }
    free(A175091_terms);
    A175091_terms = t;
    A175091_cnt = cnt;
    A175091_limit = L;
    free(sg);
    free(hist);
}

seq_t a(idx_t n)
{
    if (n < 1)
        return 0;
    while (A175091_cnt < n) {
        idx_t L = A175091_limit ? A175091_limit * 2 : 1024;
        idx_t want = n * 4 + 1024;
        if (L < want)
            L = want;
        idx_t before = A175091_limit;
        A175091_build(L);
        if (A175091_limit == before)
            return 0;
    }
    return (seq_t)A175091_terms[n - 1];
}
