/*
 * A056629  a(n) = A034444(A056627(n)).
 * https://oeis.org/A056629
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 2^k, k = #{primes p <= n : v_p(n!) = 2 or v_p(n!) >= 4},
 *            i.e. a(n) = A034444(A056627(n)) = 2^omega(A056627(n))
 * Range:     u8 n <= 45, u16 n <= 66, u32 n <= 66, u64 n <= 66, u128 n <= 66,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 66 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    seq_t result = (seq_t)1;
    for (idx_t p = 2; p <= n; ++p) {
        bool prime = true;
        for (idx_t d = 2; d <= p / d; ++d) {
            if (p % d == 0) { prime = false; break; }
        }
        if (!prime) continue;

        /* Legendre exponent of p in n! */
        idx_t e = 0;
        idx_t t = n / p;
        while (t) {
            e += t;
            t /= p;
        }
        if (e == 2 || e >= 4)
            result <<= 1;
    }
    return result;
}
