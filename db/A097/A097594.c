/*
 * A097594  a(n) = (a(n-1) mod a(n-2)) + a(n-2), a(0) = 3, a(1) = 2.
 * https://oeis.org/A097594
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = F(3 + floor(n/2) + 2 (n mod 2)) (data 2, 5, 3, 8, 5, 13, ...; additions only)
 * Range:     u8 n <= 18, u16 n <= 40, u32 n <= 86, u64 n <= 178,
 *            u128 n <= 364, big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    uint64_t m = 3 + (uint64_t)n / 2 + 2 * ((uint64_t)n & 1);
    seq_t f0 = 0, f1 = 1;
    for (uint64_t i = 0; i < m; i++) { seq_t t = f0 + f1; f0 = f1; f1 = t; }
    return f0;
}
