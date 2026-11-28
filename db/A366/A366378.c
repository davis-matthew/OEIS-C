/*
 * A366378  Numbers k such that A057889(k) == k (mod 3), where A057889 is the
 *          bijective bit-reverse.
 * https://oeis.org/A366378
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 0 with A057889(k) == k (mod 3); found by direct
 *            search, A057889(k) = reverse binary digits of odd part of k
 *            times 2^(trailing zeros)
 * Range:     u8 n <= 81, u16 n <= 81, u32 n <= 81, u64 n <= 81, u128 n <= 81,
 *            big any n
 * Validated: partial, pass, 81 terms through n = 81 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A057889_rev(uint64_t k)
{
    if (k == 0) return 0;
    unsigned tz = 0;
    while ((k & 1ULL) == 0) { k >>= 1; ++tz; }
    uint64_t r = 0;
    while (k) {
        r = (r << 1) | (k & 1ULL);
        k >>= 1;
    }
    return r << tz;
}

seq_t a(idx_t n)
{
    uint64_t count = 0;
    uint64_t k = 0;
    for (;; ++k) {
        if (A057889_rev(k) % 3 == k % 3) {
            ++count;
            if (count == (uint64_t)n) return (seq_t)k;
        }
    }
}
