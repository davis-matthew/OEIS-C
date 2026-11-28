/*
 * A175436  Records in A169784.
 * https://oeis.org/A175436
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th strict left-to-right record value of A169784 (number
 *            of solutions to x^2+y^2+5z^2 = m, m >= 0); computed by a sieve
 *            of r2 plus convolution, with limit doubling
 * Range:     u8 n <= 15, u16 n <= 50, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 50 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static uint64_t *A175436_rec = 0;
static size_t A175436_cnt = 0;

static void A175436_build(size_t L)
{
    int *dd = (int *)malloc((L + 1) * sizeof(int));
    uint64_t *r2 = (uint64_t *)malloc((L + 1) * sizeof(uint64_t));
    uint64_t *recs = (uint64_t *)malloc((L + 2) * sizeof(uint64_t));
    if (!dd || !r2 || !recs) {
        free(dd); free(r2); free(recs);
        return;
    }
    for (size_t i = 0; i <= L; ++i) dd[i] = 0;
    for (size_t d = 1; d <= L; ++d) {
        int s = (d % 4 == 1) ? 1 : ((d % 4 == 3) ? -1 : 0);
        if (s == 0) continue;
        for (size_t m = d; m <= L; m += d) dd[m] += s;
    }
    r2[0] = 1;
    for (size_t m = 1; m <= L; ++m) r2[m] = (uint64_t)(4 * dd[m]);

    size_t cnt = 0;
    bool have = false;
    uint64_t best = 0;
    for (size_t m = 0; m <= L; ++m) {
        uint64_t v = r2[m];
        for (size_t c = 1; 5 * c * c <= m; ++c)
            v += 2 * r2[m - 5 * c * c];
        if (!have || v > best) {
            have = true;
            best = v;
            recs[cnt++] = v;
        }
    }
    free(dd);
    free(r2);
    free(A175436_rec);
    A175436_rec = recs;
    A175436_cnt = cnt;
}

seq_t a(idx_t n)
{
    static size_t L = 512;
    if (n == 0) return 0;
    while ((size_t)n > A175436_cnt) {
        size_t before = A175436_cnt;
        L *= 2;
        A175436_build(L);
        if (A175436_cnt == before && A175436_rec == 0) return 0;
    }
    return (seq_t)A175436_rec[(size_t)n - 1];
}
