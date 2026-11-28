/*
 * A079432  a(n) = A079431(A079431(n)).
 * https://oeis.org/A079432
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A079431(A079431(n)); A079431(n) = least m>n with
 *            A078701(m)=A078701(n) (search)
 * Range:     u8 n <= 63, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A079431_lopf(uint64_t v)
{
    while ((v & 1ULL) == 0)
        v >>= 1;
    if (v == 1)
        return 1;
    for (uint64_t d = 3; d * d <= v; d += 2) {
        if (v % d == 0)
            return d;
    }
    return v;
}

static uint64_t A079431_next(uint64_t n)
{
    uint64_t p = A079431_lopf(n);
    if (p == 1)
        return n << 1;
    uint64_t m = n + 1;
    for (;;) {
        if (A079431_lopf(m) == p)
            return m;
        ++m;
    }
}

seq_t a(idx_t n)
{
    uint64_t x = A079431_next((uint64_t)n);
    return (seq_t)A079431_next(x);
}
