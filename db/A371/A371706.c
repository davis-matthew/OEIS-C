/*
 * A371706  a(n) is the least k > 0 such that n^k contains the digit 1.
 * https://oeis.org/A371706
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   least k > 0 such that the decimal expansion of n^k contains a 1 (n^k is kept exactly
 *            as a decimal digit array)
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

seq_t a(idx_t n)
{
    uint64_t b = (uint64_t)n;
    size_t cap = 64, len = 1;
    uint32_t *d = (uint32_t *)calloc(cap, 4);          /* base 10^9, little-endian */
    d[0] = 1;
    for (seq_t k = 1;; k++) {
        unsigned __int128 c = 0;
        for (size_t i = 0; i < len; i++) { c += (unsigned __int128)d[i] * b; d[i] = (uint32_t)(c % 1000000000u); c /= 1000000000u; }
        while (c) { if (len == cap) { cap *= 2; d = (uint32_t *)realloc(d, cap * 4); } d[len++] = (uint32_t)(c % 1000000000u); c /= 1000000000u; }
        for (size_t i = 0; i < len; i++) {
            uint32_t v = d[i];
            for (int j = 0; j < 9 && (i + 1 < len || v); j++) { if (v % 10 == 1) { free(d); return k; } v /= 10; }
        }
    }
}
