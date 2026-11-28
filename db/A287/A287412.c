/*
 * A287412  Positions of 0 in A287411.
 * https://oeis.org/A287412
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = 3n if A287411(n) = 1, else 3n-2 (one 0 per block of 3 in
 *            A287411)
 * Range:     u8 n <= 85, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

static const unsigned A287412_map[3][3] = {
    {0, 1, 2},
    {1, 2, 0},
    {0, 2, 1}
};

static unsigned A287411_sym(idx_t n) {
    uint8_t stack[64];
    size_t top = 0;
    while (n > 1) {
        stack[top++] = (uint8_t)((n - 1) % 3U);
        n = (n - 1) / 3U + 1U;
    }
    unsigned value = 0;
    while (top) {
        uint8_t offset = stack[--top];
        value = A287412_map[value][offset];
    }
    return value;
}

seq_t a(idx_t n) {
    seq_t r = (seq_t)n * 3;
    if (A287411_sym(n) == 1) return r;
    return r - 2;
}
