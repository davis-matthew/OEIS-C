/*
 * A130541  Duplicate of A128489.
 * https://oeis.org/A130541
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = T_{floor((r-j)/j)+1}, T_k = k*(k+1)/2, r the row with
 *            T_{r-1} < n <= T_r, j = n - T_{r-1} (duplicate of A128489)
 * Range:     i8 n <= 45, i16 n <= 45, i32 n <= 45, i64 n <= 45, i128 n <= 45,
 *            big any n
 * Validated: partial, pass, 45 terms through n = 45 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t A128489_a(idx_t n)
{
    idx_t low = 1;
    idx_t high = 1;
    while (true) {
        unsigned __int128 tri = (unsigned __int128)high * (high + 1ull) / 2ull;
        if (tri >= n)
            break;
        high <<= 1;
    }
    while (low < high) {
        idx_t mid = low + ((high - low) >> 1);
        unsigned __int128 tri = (unsigned __int128)mid * (mid + 1ull) / 2ull;
        if (tri >= n)
            high = mid;
        else
            low = mid + 1;
    }
    idx_t r = low;

    unsigned __int128 prev_tri = (unsigned __int128)(r - 1) * r / 2ull;
    unsigned __int128 j128 = (unsigned __int128)n - prev_tri;
    idx_t j = (idx_t)j128;

    idx_t k = (r - j) / j + 1;

    seq_t kk = (seq_t)k;
    return (kk * (kk + (seq_t)1ull)) / (seq_t)2ull;
}

seq_t a(idx_t n)
{
    return A128489_a(n);
}
