/*
 * A266985  Least positive integer x such that n + x^3 = y^2 + z^5 for some
 *          positive integers y and z, or 0 if no such x exists.
 * https://oeis.org/A266985
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least x >= 1 with n + x^3 = y^2 + z^5, y, z >= 1 (unbounded search)
 * Range:     u8 n <= 76, u16 n <= 765, u32 n <= 3800, u64 n <= 3800,
 *            u128 n <= 3800, big any n
 * Validated: full, pass, 3801 terms through n = 3800 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int is_sq(unsigned __int128 v)
{
    uint64_t r = 0;
    for (uint64_t b = (uint64_t)1 << 63; b; b >>= 1) {
        unsigned __int128 t = (unsigned __int128)(r + b) * (r + b);
        if (t <= v) r += b;
    }
    return (unsigned __int128)r * r == v;
}

seq_t a(idx_t n)
{
    for (uint64_t x = 1;; x++) {
        unsigned __int128 t = (unsigned __int128)n + (unsigned __int128)x * x * x;
        for (uint64_t z = 1;; z++) {
            unsigned __int128 z5 = (unsigned __int128)z * z * z * z * z;
            if (z5 >= t) break;                 /* y >= 1 needs z^5 < t */
            if (is_sq(t - z5)) return (seq_t)x;
        }
    }
}
