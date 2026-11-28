/*
 * A171127  Numbers k such that A169611(k) = 2.
 * https://oeis.org/A171127
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k such that A169611(k) = v2(k)+v3(k) = 2; computed
 *            by linear search
 * Range:     u8 n <= 44, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static unsigned A169611_a(idx_t n)
{
    unsigned count = 0;
    idx_t m = n;
    while ((m & 1) == 0) { m >>= 1; count++; }
    while (m % 3 == 0) { m /= 3; count++; }
    return count;
}

seq_t a(idx_t n)
{
    idx_t k = 0;
    idx_t found = 0;
    while (found < n) {
        k++;
        if (A169611_a(k) == 2) found++;
    }
    return (seq_t)k;
}
