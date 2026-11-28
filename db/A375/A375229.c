/*
 * A375229  Numbers k such that A299090(k) is even.
 * https://oeis.org/A375229
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy, base
 * Formula:   a(n) = n-th k such that A299090(k) is even, where A299090(k) =
 *            floor(log2(max prime exponent of k)) + 1 (A299090(1) = 0);
 *            computed by scanning k upward
 * Range:     u8 n <= 81, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A375229_even_digits(uint64_t m)
{
    uint64_t maxexp = 0, e, p;
    if (m <= 1) return 1;
    if ((m & 1ULL) == 0) {
        e = 0;
        while ((m & 1ULL) == 0) { m >>= 1; e++; }
        if (e > maxexp) maxexp = e;
    }
    for (p = 3; p <= m / p; p += 2) {
        if (m % p == 0) {
            e = 0;
            while (m % p == 0) { m /= p; e++; }
            if (e > maxexp) maxexp = e;
        }
    }
    if (m > 1 && maxexp < 1) maxexp = 1;
    int digits = 0;
    while (maxexp > 0) { digits++; maxexp >>= 1; }
    return (digits & 1) == 0;
}

seq_t a(idx_t n)
{
    uint64_t count = 0, k = 0;
    uint64_t target = (uint64_t)n;
    while (count < target) {
        k++;
        if (A375229_even_digits(k)) count++;
    }
    return (seq_t)k;
}
