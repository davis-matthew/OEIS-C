/*
 * A374800  Inverse permutation to A374799.
 * https://oeis.org/A374800
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, look, base
 * Formula:   a(n) = index of n in the flat table A374799, i.e. sum_{j<r}
 *            3^popcount(j) + #{m in row r : m < n}, where n = d(d+1)/2 + x, y
 *            = d - x, r = x OR y (no search of the whole table needed)
 * Range:     u8 n <= 135, u16 n <= 8192, u32 n <= 8192, u64 n <= 8192,
 *            u128 n <= 8192, big any n
 * Validated: full, pass, 8193 terms through n = 8192 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    uint64_t m = (uint64_t)n;
    uint64_t d = 0;
    while ((d + 1) * (d + 2) / 2 <= m) ++d;
    uint64_t x = m - d * (d + 1) / 2;
    uint64_t y = d - x;
    uint64_t r = x | y;

    /* cumulative size of rows < r */
    seq_t cum = 0;
    int k = 0;
    for (int b = 63; b >= 0; --b) {
        if ((r >> b) & 1) {
            seq_t t = 1;
            for (int i = 0; i < k; ++i) t *= 3;
            for (int i = 0; i < b; ++i) t *= 4;
            cum += t;
            ++k;
        }
    }

    uint64_t bits[64];
    int w = 0;
    for (int b = 0; b < 64; ++b)
        if ((r >> b) & 1) bits[w++] = (uint64_t)1 << b;

    uint64_t size = 1;
    for (int i = 0; i < w; ++i) size *= 3;

    uint64_t cnt = 0;
    for (uint64_t t = 0; t < size; ++t) {
        uint64_t u = t, xx = 0, yy = 0;
        for (int i = 0; i < w; ++i) {
            uint64_t dg = u % 3;
            u /= 3;
            if (dg == 0) xx |= bits[i];
            else if (dg == 1) yy |= bits[i];
            else { xx |= bits[i]; yy |= bits[i]; }
        }
        uint64_t dd = xx + yy;
        uint64_t tri = (dd % 2 == 0) ? (dd / 2) * (dd + 1) : dd * ((dd + 1) / 2);
        if (tri + xx < m) ++cnt;
    }
    return cum + (seq_t)cnt;
}
