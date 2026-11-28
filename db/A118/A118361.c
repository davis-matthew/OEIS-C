/*
 * A118361  Odd numbers missing from A118360.
 * https://oeis.org/A118361
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th odd number never visited by A118360 (x ->
 *            reverse_binary(x)+2, start 1); computed by simulating A118360
 *            one bit length at a time and marking visited values
 * Range:     u8 n <= 56, u16 n <= 56, u32 n <= 56, u64 n <= 56, u128 n <= 56,
 *            big any n
 * Validated: partial, pass, 56 terms through n = 56 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdlib.h>
#include <stdint.h>

static unsigned A118361_bitlen(seq_t x)
{
    unsigned len = 0;
    while (x) { x >>= 1; ++len; }
    return len;
}

static seq_t A118361_rev(seq_t x)
{
    unsigned len = A118361_bitlen(x);
    seq_t r = 0;
    for (unsigned i = 0; i < len; ++i) {
        r = (r << 1) | ((x >> i) & 1);
    }
    return r;
}

seq_t a(idx_t n)
{
    seq_t cur = 1;
    idx_t remaining = n;
    for (unsigned k = 2; k <= 40; ++k) {
        seq_t base = (seq_t)1 << (k - 1);
        size_t cnt = (size_t)1 << (k - 2);
        unsigned char *bits = (unsigned char *)calloc((cnt >> 3) + 1, 1);
        if (!bits) return (seq_t)0;
        while (A118361_bitlen(cur) < k) {
            cur = A118361_rev(cur) + 2;
        }
        while (A118361_bitlen(cur) == k) {
            size_t i = (size_t)((cur - base) >> 1);
            if (bits[i >> 3] & (1u << (i & 7))) break; /* cycle guard */
            bits[i >> 3] |= (unsigned char)(1u << (i & 7));
            cur = A118361_rev(cur) + 2;
        }
        for (size_t i = 0; i < cnt; ++i) {
            if (!(bits[i >> 3] & (1u << (i & 7)))) {
                if (--remaining == 0) {
                    free(bits);
                    return base + (seq_t)(2 * i) + 1;
                }
            }
        }
        free(bits);
    }
    return (seq_t)0;
}
