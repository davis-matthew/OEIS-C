/*
 * A097052  First occurrence of n in A096036 or 0 if n does not appear.
 * https://oeis.org/A097052
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k with A096036(k) = n, else 0; A096036(k) =
 *            ceiling(k/A096036(ceiling(k/2))), A096036(1) = 1. Computed by a
 *            linear search over k, stopping when whole dyadic blocks of k
 *            have all values > n
 * Range:     u8 n <= 18, u16 n <= 58, u32 n <= 58, u64 n <= 58, u128 n <= 58,
 *            big any n
 * Validated: partial, pass, 58 terms through n = 58 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A096036_val(uint64_t k)
{
    uint64_t chain[70];
    int d = 0;
    while (k > 1) {
        chain[d++] = k;
        k = k / 2 + (k & 1);
    }
    uint64_t v = 1;
    while (d > 0) {
        uint64_t m = chain[--d];
        v = m / v + ((m % v) ? 1 : 0);
    }
    return v;
}

seq_t a(idx_t n)
{
    uint64_t target = (uint64_t)n;
    if (target == 1) return (seq_t)1;
    uint64_t lo = 2;          /* block (lo/2 .. lo] i.e. indices lo..2lo-1 */
    int bad_blocks = 0;
    while (lo < ((uint64_t)1 << 62)) {
        uint64_t hi = lo * 2;   /* exclusive */
        uint64_t mn = UINT64_MAX;
        for (uint64_t k = lo; k < hi; k++) {
            uint64_t v = A096036_val(k);
            if (v == target) return (seq_t)k;
            if (v < mn) mn = v;
        }
        if (mn > target) {
            bad_blocks++;
            if (bad_blocks >= 2) return (seq_t)0;
        } else {
            bad_blocks = 0;
        }
        lo = hi;
    }
    return (seq_t)0;
}
