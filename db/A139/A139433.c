/*
 * A139433  a(n) = the n-th nonnegative integer m where A139432(m) = 0.
 * https://oeis.org/A139433
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 0 with A139432(m) = 0, where A139432(0)=0 and
 *            A139432(m) = A139432(m-1) - d(m) if A139432(m-1) >= d(m), else
 *            A139432(m-1) + d(m); computed by a divisor-count sieve and a
 *            running walk, extending the limit as needed
 * Range:     u8 n <= 12, u16 n <= 1417, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t *A139433_zeros = 0;
static uint64_t A139433_cnt = 0;

static void A139433_build(uint64_t limit)
{
    uint32_t *d = (uint32_t *)calloc((size_t)limit + 1, sizeof(uint32_t));
    uint64_t *z = (uint64_t *)malloc(sizeof(uint64_t) * ((size_t)limit + 1));
    uint64_t i, j, s = 0, c = 0;
    if (!d || !z) { free(d); free(z); return; }
    for (i = 1; i <= limit; i++)
        for (j = i; j <= limit; j += i)
            d[j]++;
    z[c++] = 0;
    for (i = 1; i <= limit; i++) {
        uint64_t di = d[i];
        if (s >= di) s -= di; else s += di;
        if (s == 0) z[c++] = i;
    }
    free(d);
    free(A139433_zeros);
    A139433_zeros = z;
    A139433_cnt = c;
}

seq_t a(idx_t n)
{
    static uint64_t limit = 0;
    if (limit == 0) limit = 4096;
    while (A139433_cnt < (uint64_t)n) {
        uint64_t before = A139433_cnt;
        if (A139433_zeros) limit *= 4;
        A139433_build(limit);
        if (A139433_cnt == before && A139433_cnt < (uint64_t)n && !A139433_zeros)
            return (seq_t)0;
    }
    return (seq_t)A139433_zeros[n - 1];
}
