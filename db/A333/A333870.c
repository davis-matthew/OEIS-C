/*
 * A333870  The number of iterations of the absolute Möbius divisor function
 *          (A173557) required to reach from n to 1.
 * https://oeis.org/A333870
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 0; for n > 1, a(n) = 1 + a(A173557(n)), where A173557(n)
 *            = Product_{primes p | n} (p-1)
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static uint64_t A173557_f(uint64_t m)
{
    if (m <= 1)
        return 1;
    uint64_t result = 1;
    for (uint64_t p = 2; p <= m / p; ++p) {
        if ((m % p) == 0) {
            result *= (p - 1);
            do {
                m /= p;
            } while ((m % p) == 0);
        }
    }
    if (m > 1)
        result *= (m - 1);
    return result;
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    unsigned count = 0;
    while (m > 1) {
        m = A173557_f(m);
        ++count;
    }
    return (seq_t)count;
}
