/*
 * A391120  a(n) is the least k for which n^k contains at least one decimal
 *          digit 9, or -1 if there is no such k.
 * https://oeis.org/A391120
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, base
 * Formula:   a(n) = least k with a decimal digit 9 in n^k (a(10m) = a(m)); -1 exactly when n is a power
 *            of 10 (all powers are 10^j); n^k is kept exactly as a decimal digit array
 * Range:     i8 n <= 10000, i16 n <= 10000, i32 n <= 10000, i64 n <= 10000,
 *            i128 n <= 10000, big any n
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
    while (b % 10 == 0) b /= 10;
    if (b == 1) return (seq_t)-1;
    size_t cap = 64, len = 1;
    uint32_t *d = (uint32_t *)calloc(cap, 4);          /* base 10^9, little-endian */
    d[0] = 1;
    for (seq_t k = 1;; k++) {
        unsigned __int128 c = 0;
        for (size_t i = 0; i < len; i++) { c += (unsigned __int128)d[i] * b; d[i] = (uint32_t)(c % 1000000000u); c /= 1000000000u; }
        while (c) { if (len == cap) { cap *= 2; d = (uint32_t *)realloc(d, cap * 4); } d[len++] = (uint32_t)(c % 1000000000u); c /= 1000000000u; }
        for (size_t i = 0; i < len; i++)
            for (uint32_t v = d[i]; v; v /= 10) if (v % 10 == 9) { free(d); return k; }
    }
}
