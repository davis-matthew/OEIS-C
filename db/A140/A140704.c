/*
 * A140704  A051731^3 * A000012.
 * https://oeis.org/A140704
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Sum_{d|n, d>=k} d_3(n/d), where d_3 = A007425 (number
 *            of ordered factorizations into 3 factors); a(n) is the row-major
 *            flattening of T
 * Range:     u8 n <= 78, u16 n <= 78, u32 n <= 78, u64 n <= 78, u128 n <= 78,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 78 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A140704_d3(idx_t m)
{
    seq_t result = 1;
    for (idx_t p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            idx_t e = 0;
            while (m % p == 0) {
                m /= p;
                e++;
            }
            result *= (seq_t)((e + 1) * (e + 2) / 2);
        }
    }
    if (m > 1) result *= 3;
    return result;
}

seq_t a(idx_t n)
{
    uint64_t lo = 1, hi = (uint64_t)n;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        unsigned __int128 cum = (unsigned __int128)mid * (mid + 1) / 2;
        if (cum >= (unsigned __int128)n) hi = mid;
        else lo = mid + 1;
    }
    uint64_t r = lo;
    uint64_t k = (uint64_t)n - r * (r - 1) / 2;

    seq_t total = 0;
    for (uint64_t i = 1; i <= r / i; i++) {
        if (r % i == 0) {
            uint64_t j = r / i;
            if (i >= k) total += A140704_d3(r / i);
            if (j != i && j >= k) total += A140704_d3(r / j);
        }
    }
    return total;
}
