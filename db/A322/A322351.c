/*
 * A322351  a(n) = min(A003557(n), A173557(n)).
 * https://oeis.org/A322351
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = min(A003557(n), A173557(n)), where A003557(n) = n/rad(n)
 *            and A173557(n) = Product_{primes p | n} (p-1)
 * Range:     u8 n <= 256, u16 n <= 16384, u32 n <= 16384, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t quot = 1;   /* A003557: product of p^(e-1) */
    seq_t prod = 1;   /* A173557: product of (p-1) */
    uint64_t m = (uint64_t)n;

    for (uint64_t p = 2; p <= m / p; ++p) {
        if (m % p == 0) {
            prod *= (seq_t)(p - 1);
            m /= p;
            while (m % p == 0) {
                m /= p;
                quot *= (seq_t)p;
            }
        }
    }
    if (m > 1)
        prod *= (seq_t)(m - 1);

    return (quot < prod) ? quot : prod;
}
