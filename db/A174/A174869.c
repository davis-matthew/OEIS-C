/*
 * A174869  a(n) is 0 if n is a power of 2, otherwise the smallest k > 0 such
 *          that A006530(n+k) < A006530(n).
 * https://oeis.org/A174869
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 0 if n is a power of 2, else least k>0 with A006530(n+k)
 *            < A006530(n); computed by direct search
 * Range:     u8 n <= 575, u16 n <= 8192, u32 n <= 8192, u64 n <= 8192,
 *            u128 n <= 8192, big any n
 * Validated: full, pass, 8192 terms through n = 8192 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A006530_gpf(uint64_t m)
{
    if (m == 1)
        return 1;
    uint64_t g = 1;
    while (m % 2 == 0) {
        g = 2;
        m /= 2;
    }
    for (uint64_t i = 3; i * i <= m; i += 2) {
        while (m % i == 0) {
            g = i;
            m /= i;
        }
    }
    if (m > 1)
        g = m;
    return g;
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    if ((m & (m - 1)) == 0)
        return (seq_t)0;
    uint64_t g = A006530_gpf(m);
    uint64_t k = 1;
    while (A006530_gpf(m + k) >= g)
        k++;
    return (seq_t)k;
}
