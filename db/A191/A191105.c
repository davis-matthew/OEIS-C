/*
 * A191105  Positions of 2 in A190893.
 * https://oeis.org/A191105
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k such that floor(3*e*k) - 3*floor(e*k) = 2
 *            (A190893(k) = 2); found by a linear search using fixed-point e
 * Range:     u8 n <= 74, u16 n <= 74, u32 n <= 74, u64 n <= 74, u128 n <= 74,
 *            big any n
 * Validated: partial, pass, 74 terms through n = 74 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

typedef unsigned __int128 A191105_u128;

static uint64_t A191105_e62(void)
{
    static uint64_t cached = 0;
    if (cached) return cached;
    A191105_u128 term = ((A191105_u128)1) << 100;
    A191105_u128 sum = 0;
    unsigned k = 1;
    while (term) {
        sum += term;
        term /= k;
        k++;
    }
    cached = (uint64_t)(sum >> 38);
    return cached;
}

seq_t a(idx_t n)
{
    uint64_t E = A191105_e62();
    idx_t k = 0;
    idx_t count = 0;
    while (count < n) {
        k++;
        A191105_u128 ke = (A191105_u128)k * E;
        A191105_u128 f3 = (3 * ke) >> 62;
        A191105_u128 f1 = ke >> 62;
        if (f3 - 3 * f1 == 2) count++;
    }
    return (seq_t)k;
}
