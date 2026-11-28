/*
 * A332994  a(1) = 1, for n > 1, a(n) = n + a(A052126(n)).
 * https://oeis.org/A332994
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 1; for n > 1, a(n) = n + a(n / A006530(n)), i.e. a(n) = n
 *            + a(A052126(n))
 * Range:     u8 n <= 191, u16 n <= 16384, u32 n <= 16384, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A332994_gpf(uint64_t m)
{
    uint64_t largest = 1;
    while (m % 2ULL == 0ULL) { largest = 2; m /= 2ULL; }
    for (uint64_t d = 3; d <= m / d; d += 2) {
        while (m % d == 0ULL) { largest = d; m /= d; }
    }
    if (m > 1) largest = m;
    return largest;
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    seq_t sum = (seq_t)1;
    while (m > 1) {
        sum += (seq_t)m;
        m /= A332994_gpf(m);
    }
    return sum;
}
