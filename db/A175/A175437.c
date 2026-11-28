/*
 * A175437  Where records occur in A169784.
 * https://oeis.org/A175437
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position (index, offset 0 of A169784) of the n-th strict
 *            left-to-right record of A169784(m) = sum_{c, 5c^2<=m} (2-[c=0])
 *            * r2(m-5c^2); computed by sieve with a doubling limit
 * Range:     u8 n <= 12, u16 n <= 47, u32 n <= 47, u64 n <= 47, u128 n <= 47,
 *            big any n
 * Validated: partial, pass, 47 terms through n = 47 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static size_t A175437_cnt = 0;
static size_t A175437_cap = 0;
static uint64_t *A175437_pos = 0;

static void A175437_compute(size_t L)
{
    int *s = (int*)calloc(L + 1, sizeof(int));
    uint64_t *r2 = (uint64_t*)calloc(L + 1, sizeof(uint64_t));
    if (!s || !r2) { free(s); free(r2); return; }
    for (size_t d = 1; d <= L; d++) {
        int v = (d % 4 == 1) ? 1 : ((d % 4 == 3) ? -1 : 0);
        if (!v) continue;
        for (size_t m = d; m <= L; m += d) s[m] += v;
    }
    r2[0] = 1;
    for (size_t m = 1; m <= L; m++) r2[m] = (uint64_t)4 * (uint64_t)s[m];

    A175437_cnt = 0;
    uint64_t best = 0;
    bool first = true;
    for (size_t m = 0; m <= L; m++) {
        uint64_t tot = r2[m];
        for (size_t c = 1; 5 * c * c <= m; c++)
            tot += 2 * r2[m - 5 * c * c];
        if (first || tot > best) {
            first = false;
            best = tot;
            if (A175437_cnt == A175437_cap) {
                size_t nc = A175437_cap ? A175437_cap * 2 : 64;
                uint64_t *np = (uint64_t*)realloc(A175437_pos, nc * sizeof(uint64_t));
                if (!np) break;
                A175437_pos = np;
                A175437_cap = nc;
            }
            A175437_pos[A175437_cnt++] = (uint64_t)m;
        }
    }
    free(s);
    free(r2);
}

seq_t a(idx_t n)
{
    static size_t limit = 0;
    if (n < 1) return 0;
    while (A175437_cnt < (size_t)n) {
        size_t old = limit;
        limit = limit ? limit * 2 : 4096;
        A175437_compute(limit);
        if (limit == old) break;
    }
    if ((size_t)n > A175437_cnt) return 0;
    return (seq_t)A175437_pos[n - 1];
}
