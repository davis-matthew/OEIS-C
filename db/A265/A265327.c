/*
 * A265327  Smallest m such that A238324(m) = n.
 * https://oeis.org/A265327
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least m with A238324(m) = n, where A238324(1) = 1 and
 *            A238324(m+1) = A238324(m) - 2m - 1 if A238324(m) > 2m + 1, else
 *            A238324(m) + 2m + 1. Computed by simulating the recurrence until
 *            value n first appears
 * Range:     u8 n <= 33, u16 n <= 7656, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

seq_t a(idx_t n)
{
    static uint64_t *first = 0;
    static uint64_t cap = 0;
    static uint64_t m = 0, v = 0;

    if (n == 0)
        return 0;

    if (first == 0 || (uint64_t)n >= cap) {
        uint64_t ncap = (uint64_t)n + 1;
        if (ncap < cap * 2)
            ncap = cap * 2;
        if (ncap < 1024)
            ncap = 1024;
        if (first)
            free(first);
        first = (uint64_t *)calloc((size_t)ncap, sizeof(uint64_t));
        cap = ncap;
        m = 1;
        v = 1;
        first[1] = 1;
    }

    while (first[n] == 0) {
        uint64_t step = 2 * m + 1;
        if (v > step)
            v -= step;
        else
            v += step;
        m++;
        if (v < cap && first[v] == 0)
            first[v] = m;
    }
    return (seq_t)first[n];
}
