/*
 * A131953  A130321 + A059268 - A000012(signed).
 * https://oeis.org/A131953
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(r,c) = 2^(r-c) + 2^c - (-1)^(r-c), 0 <= c <= r, read by rows;
 *            a(n) = T(r,c) with n = r(r+1)/2 + c
 * Range:     u8 n <= 35, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 54 (2026-11-21)
 * Helpers:   pow2
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/pow2.h"

seq_t a(idx_t n)
{
    idx_t cum = 0;
    idx_t r = 0;
    while (cum + r + 1 <= n) {
        cum += r + 1;
        r++;
    }
    idx_t c = n - cum;
    idx_t d = r - c;
    seq_t s = pow2(d) + pow2(c);
    if (d & 1ULL)
        return s + 1;
    return s - 1;
}
