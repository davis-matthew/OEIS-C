/*
 * A147795  If n=A000695(k_n)+2*A000695(l_n), then a(n) is the number of
 *          nonnegative integers m<n such that k_m differs from k_n and l_m
 *          differs from l_n.
 * https://oeis.org/A147795
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n - A059905(n) - A059906(n) (k = even-indexed bits of n,
 *            l = odd-indexed bits, compressed)
 * Range:     u8 n <= 63, u16 n <= 63, u32 n <= 63, u64 n <= 63, u128 n <= 63,
 *            big any n
 * Validated: partial, pass, 64 terms through n = 63 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    uint64_t x = (uint64_t)n;
    uint64_t k = 0, l = 0;
    int pos = 0;
    while (x) {
        k |= (x & 1ULL) << pos;
        l |= ((x >> 1) & 1ULL) << pos;
        x >>= 2;
        pos++;
    }
    return (seq_t)n - (seq_t)k - (seq_t)l;
}
