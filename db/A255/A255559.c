/*
 * A255559  One-based column index of n in array A255555.
 * https://oeis.org/A255559
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 1; for n > 1, if n = A005187(k) then a(n) = 1 + a(k-1),
 *            otherwise a(n) = 1 (inverse of A005187 found by binary search,
 *            iterated)
 * Range:     u8 n <= 8192, u16 n <= 8192, u32 n <= 8192, u64 n <= 8192,
 *            u128 n <= 8192, big any n
 * Validated: full, pass, 8192 terms through n = 8192 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static unsigned __int128 A255559_f(uint64_t k)
{
    unsigned __int128 r = 0;
    uint64_t p = k;
    while (p > 0) {
        r += p;
        p >>= 1;
    }
    return r;
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    uint64_t count = 1;
    while (m > 1) {
        uint64_t lo = 1, hi = m, found = 0;
        while (lo <= hi) {
            uint64_t mid = lo + (hi - lo) / 2;
            unsigned __int128 v = A255559_f(mid);
            if (v == (unsigned __int128)m) { found = mid; break; }
            if (v < (unsigned __int128)m) lo = mid + 1;
            else hi = mid - 1;
        }
        if (found == 0) break;
        count++;
        m = found - 1;
    }
    return (seq_t)count;
}
