/*
 * A178051  Peak values of mountain numbers (cf. A134941).
 * https://oeis.org/A178051
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, fini, full, nonn
 * Formula:   a(n) = A054055(A134941(n)): the largest digit of the n-th
 *            mountain number (generated, sorted, then max digit taken)
 * Range:     u8 n <= 21846, u16 n <= 21846, u32 n <= 21846, u64 n <= 21846,
 *            u128 n <= 21846, big any n
 * Validated: full, pass, 21846 terms through n = 21846 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static int mtn_cmp(const void *x, const void *y)
{
    uint64_t p = *(const uint64_t *)x, q = *(const uint64_t *)y;
    return (p < q) ? -1 : (p > q) ? 1 : 0;
}

static uint64_t mtn_cache[21846];
static int mtn_ready = 0;

seq_t a(idx_t n)
{
    if (!mtn_ready) {
        size_t pos = 0;
        mtn_cache[pos++] = 1;
        for (int m = 2; m <= 9; ++m) {
            int k = m - 2;
            uint64_t total = (uint64_t)1 << (2 * k);
            for (uint64_t mask = 0; mask < total; ++mask) {
                uint64_t val = 1;
                for (int d = 2; d <= m - 1; ++d) {
                    int st = (int)((mask >> (2 * (d - 2))) & 3);
                    if (st == 0 || st == 2) val = val * 10 + (uint64_t)d;
                }
                val = val * 10 + (uint64_t)m;
                for (int d = m - 1; d >= 2; --d) {
                    int st = (int)((mask >> (2 * (d - 2))) & 3);
                    if (st == 1 || st == 2) val = val * 10 + (uint64_t)d;
                }
                val = val * 10 + 1;
                mtn_cache[pos++] = val;
            }
        }
        qsort(mtn_cache, pos, sizeof(uint64_t), mtn_cmp);
        mtn_ready = 1;
    }
    uint64_t v = mtn_cache[(size_t)(n - 1)];
    unsigned mx = 0;
    while (v != 0) {
        unsigned d = (unsigned)(v % 10);
        if (d > mx) mx = d;
        v /= 10;
    }
    return (seq_t)mx;
}
