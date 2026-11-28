/*
 * A299485  List of pairs (a,b) where in the n-th pair, a = number of even
 *          divisors of n and b = number of odd divisors of n.
 * https://oeis.org/A299485
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   flattened rows (a,b) = (A183063(k), A001227(k)); a(2k-1) =
 *            A183063(k) = v2(k)*tau(odd(k)), a(2k) = A001227(k) = tau(odd(k))
 * Range:     u8 n <= 104, u16 n <= 104, u32 n <= 104, u64 n <= 104,
 *            u128 n <= 104, big any n
 * Validated: partial, pass, 104 terms through n = 104 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t k = (n + 1) / 2;
    idx_t m = k;
    idx_t v = 0;
    while (m > 0 && (m & 1ULL) == 0ULL) {
        m >>= 1;
        v++;
    }
    idx_t d = 1;
    for (idx_t p = 3; p <= m / p; p += 2) {
        if (m % p == 0) {
            idx_t e = 0;
            while (m % p == 0) {
                m /= p;
                e++;
            }
            d *= (e + 1);
        }
    }
    if (m > 1)
        d *= 2;
    if (n & 1ULL)
        return (seq_t)v * (seq_t)d;
    return (seq_t)d;
}
