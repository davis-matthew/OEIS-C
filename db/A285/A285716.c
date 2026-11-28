/*
 * A285716  a(n) = A080791(A245611(n)).
 * https://oeis.org/A285716
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 0; for n >= 2, a(n) = Omega(2n-1) - 1, where Omega counts
 *            prime factors with multiplicity (A091304(n)-1)
 * Range:     u8 n <= 8192, u16 n <= 8192, u32 n <= 8192, u64 n <= 8192,
 *            u128 n <= 8192, big any n
 * Validated: full, pass, 8192 terms through n = 8192 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n <= 1)
        return (seq_t)0;
    uint64_t m = 2ULL * (uint64_t)n - 1ULL;
    unsigned cnt = 0;
    for (uint64_t d = 3; d <= m / d; d += 2) {
        while (m % d == 0) {
            m /= d;
            cnt++;
        }
    }
    if (m > 1)
        cnt++;
    return (seq_t)(cnt - 1);
}
