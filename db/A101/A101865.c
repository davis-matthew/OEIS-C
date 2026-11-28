/*
 * A101865  Third row of A101858.
 * https://oeis.org/A101865
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 3*n + 4*floor(n*phi), phi = (1+sqrt(5))/2 (row 3 of
 *            A101858: T(3,n) = 3*n + floor(3*phi)*floor(n*phi), floor(3*phi)
 *            = 4; floor(n*phi) = floor((n + isqrt(5*n^2))/2))
 * Range:     u8 n <= 27, u16 n <= 57, u32 n <= 57, u64 n <= 57, u128 n <= 57,
 *            big any n
 * Validated: partial, pass, 57 terms through n = 57 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static uint64_t A101865_floor_phi_small(uint64_t k)
{
    unsigned __int128 x = (unsigned __int128)5 * k * k;
    uint64_t lo = 0, hi = UINT64_MAX;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo) / 2 + ((hi - lo) & 1);
        if ((unsigned __int128)mid * mid <= x) lo = mid; else hi = mid - 1;
    }
    return (uint64_t)(((unsigned __int128)k + lo) / 2);
}

/* Newton integer square root over seq_t (used only for huge n) */
static seq_t A101865_isqrt(seq_t v)
{
    if (v < 2) return v;
    seq_t x = v;
    seq_t y = (x + v / x) / 2;
    while (y < x) {
        x = y;
        y = (x + v / x) / 2;
    }
    return x;
}

seq_t a(idx_t n)
{
    seq_t m;
    if (n < ((idx_t)1 << 62)) {
        m = (seq_t)A101865_floor_phi_small((uint64_t)n);
    } else {
        seq_t k = (seq_t)n;
        seq_t r = A101865_isqrt((seq_t)5 * k * k);
        m = (k + r) / 2;
    }
    return (seq_t)3 * (seq_t)n + (seq_t)4 * m;
}
