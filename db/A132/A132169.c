/*
 * A132169  Irregular triangle read by rows. A141616(n)/4.
 * https://oeis.org/A132169
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   rows k=2j: T(k,i) = (j+1)(j+2) - i(i+1); rows k=2j+1: T(k,i) =
 *            (j+2)^2 - (i+1)^2; i=0..j; row k has floor(k/2)+1 terms
 * Range:     u8 n <= 63, u16 n <= 63, u32 n <= 63, u64 n <= 63, u128 n <= 63,
 *            big any n
 * Validated: partial, pass, 64 terms through n = 63 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    /* find j with j(j+1) <= n < (j+1)(j+2) by binary search */
    uint64_t lo = 0, hi = 4294967295ULL;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo + 1) / 2;
        /* mid <= 2^32-1 so mid*(mid+1) fits in uint64 */
        if (mid * (mid + 1) <= (uint64_t)n) lo = mid;
        else hi = mid - 1;
    }
    uint64_t j = lo;
    uint64_t r = (uint64_t)n - j * (j + 1);
    seq_t J = (seq_t)j;
    if (r < j + 1) {
        seq_t i = (seq_t)r;
        return (J + 1) * (J + 2) - i * (i + 1);
    } else {
        seq_t i = (seq_t)(r - (j + 1)) + 1;
        return (J + 2) * (J + 2) - i * i;
    }
}
