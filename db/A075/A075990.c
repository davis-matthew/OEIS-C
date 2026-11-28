/*
 * A075990  Positions of records in A075988.
 * https://oeis.org/A075990
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th strict record of A075988, where
 *            A075988(m) = #{k : 1<=k<=m, 0 < m mod k < k/2}; computed by a
 *            difference-array sieve over doubling limits, then a scan for
 *            records
 * Range:     u8 n <= 47, u16 n <= 58, u32 n <= 58, u64 n <= 58, u128 n <= 58,
 *            big any n
 * Validated: partial, pass, 58 terms through n = 58 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t *rec_pos = 0;
static uint64_t rec_cnt = 0;

static void rec_rebuild(uint64_t L)
{
    uint32_t *diff = (uint32_t *)calloc((size_t)L + 3, sizeof(uint32_t));
    if (!diff) return;
    for (uint64_t k = 1; k <= L; ++k)
    {
        uint64_t h = (k - 1) / 2;
        if (h < 1) continue;
        for (uint64_t lo = k + 1; lo <= L; lo += k)
        {
            uint64_t hi = lo - 1 + h;
            if (hi > L) hi = L;
            diff[lo]++;
            diff[hi + 1]--;
        }
    }
    free(rec_pos);
    rec_pos = (uint64_t *)malloc(sizeof(uint64_t) * ((size_t)L + 1));
    rec_cnt = 0;
    int64_t best = -1;
    uint32_t cur = 0;
    for (uint64_t m = 1; m <= L; ++m)
    {
        cur += diff[m];
        if ((int64_t)cur > best)
        {
            best = (int64_t)cur;
            rec_pos[rec_cnt++] = m;
        }
    }
    free(diff);
}

seq_t a(idx_t n)
{
    static uint64_t limit = 0;
    if (limit == 0) limit = 1024;
    while (rec_cnt < (uint64_t)n)
    {
        limit *= 2;
        rec_rebuild(limit);
    }
    return (seq_t)rec_pos[n - 1];
}
