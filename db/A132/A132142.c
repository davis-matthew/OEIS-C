/*
 * A132142  Complement of A002977.
 * https://oeis.org/A132142
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th positive integer m not in A002977, where A002977
 *            contains 1 and, if m is in it, 2m+1 and 3m+1. Computed by a
 *            sieve
 * Range:     u8 n <= 189, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static idx_t *cmp_vals = NULL;
static idx_t cmp_cnt = 0;
static idx_t cmp_limit = 0;

static void build_complement(idx_t limit)
{
    unsigned char *in = (unsigned char *)calloc((size_t)limit + 1, 1);
    idx_t *vals = (idx_t *)malloc(((size_t)limit + 1) * sizeof(idx_t));
    idx_t cnt = 0, m;
    if (!in || !vals) exit(1);
    for (m = 1; m <= limit; m++) {
        unsigned char v = 0;
        if (m == 1) v = 1;
        else {
            if ((m & 1) && in[(m - 1) / 2]) v = 1;
            if (!v && m % 3 == 1 && in[(m - 1) / 3]) v = 1;
        }
        in[m] = v;
        if (!v) vals[cnt++] = m;
    }
    free(in);
    if (cmp_vals) free(cmp_vals);
    cmp_vals = vals;
    cmp_cnt = cnt;
    cmp_limit = limit;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if (cmp_cnt < n) {
        idx_t lim = cmp_limit ? cmp_limit : 64;
        while (1) {
            lim *= 2;
            if (lim < n) continue;
            build_complement(lim);
            if (cmp_cnt >= n) break;
        }
    }
    return (seq_t)cmp_vals[n - 1];
}
