/*
 * A187559  Primes arising in A187234.
 * https://oeis.org/A187559
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, easy
 * Formula:   a(n) = S(m) where m = A187234(n) and S(m) = Sum_{i<j} d(i)*d(j)
 *            over the digits of m (a prime); computed by search
 * Range:     u8 n <= 92, u16 n <= 92, u32 n <= 92, u64 n <= 92, u128 n <= 92,
 *            big any n
 * Validated: partial, pass, 92 terms through n = 92 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>

static bool A187559_small_prime(uint64_t s)
{
    if (s < 2) return false;
    for (uint64_t p = 2; p * p <= s; p++)
        if (s % p == 0) return false;
    return true;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    uint64_t m = 9;
    for (;;) {
        m++;
        uint64_t sum = 0, sumsq = 0, t = m;
        while (t) {
            uint64_t d = t % 10;
            sum += d;
            sumsq += d * d;
            t /= 10;
        }
        uint64_t s = (sum * sum - sumsq) / 2;
        if (A187559_small_prime(s)) {
            count++;
            if (count == n) return (seq_t)s;
        }
    }
}
