/*
 * A182630  T(n,k) = A002024(k+1)*n + A002262(k), n >= 0, k >= 0, read by
 *          antidiagonals.
 * https://oeis.org/A182630
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl, easy
 * Formula:   T(n,k) = A002024(k+1)*n + A002262(k), read by antidiagonals (n
 *            descending, k = d-n); a(m) with d = floor((sqrt(8m+1)-1)/2), k =
 *            m - d(d+1)/2, n = d-k
 * Range:     u8 n <= 65, u16 n <= 65, u32 n <= 65, u64 n <= 65, u128 n <= 65,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 65 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t T182630_isqrt(uint64_t x) {
    if (x < 2) return x;
    uint64_t g = x;
    while (1) {
        uint64_t nx = (g + x / g) / 2;
        if (nx >= g) return g;
        g = nx;
    }
}

/* row r of triangle containing index m (0-based), r(r+1)/2 <= m */
static uint64_t T182630_row(uint64_t m) {
    uint64_t s = T182630_isqrt(1 + 8 * m);
    return (s - 1) / 2;
}

seq_t a(idx_t m) {
    uint64_t mm = (uint64_t)m;
    uint64_t d = T182630_row(mm);
    uint64_t k = mm - d * (d + 1) / 2;
    uint64_t n = d - k;
    uint64_t r = T182630_row(k);
    uint64_t c = k - r * (r + 1) / 2;   /* A002262(k) */
    uint64_t g = r + 1;                 /* A002024(k+1) */
    return (seq_t)g * (seq_t)n + (seq_t)c;
}
