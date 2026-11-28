/*
 * A082965  a(n) = A000252(n) / A065558(n).
 * https://oeis.org/A082965
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  mult, nonn, more
 * Formula:   a(n) = Product_{p^e || n} g(p,e), where g(p,e) = (p-1)^2 *
 *            p^(3e-2) for odd p, g(2,1) = 3, g(2,e) = 2^(3e-2) for e >= 2
 *            (A000252(n)/A065558(n), both multiplicative)
 * Range:     u8 n <= 8, u16 n <= 24, u32 n <= 24, u64 n <= 24, u128 n <= 24,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 24 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t r = 1;
    idx_t m = n;
    idx_t p;
    for (p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            idx_t e = 0;
            idx_t k;
            while (m % p == 0) {
                m /= p;
                e++;
            }
            if (p == 2 && e == 1) {
                r *= 3;
            } else {
                if (p != 2) {
                    r *= (seq_t)(p - 1);
                    r *= (seq_t)(p - 1);
                }
                for (k = 0; k < 3 * e - 2; k++)
                    r *= (seq_t)p;
            }
        }
    }
    if (m > 1) {
        /* m is a prime with exponent 1 (m == 2 only if n == 2) */
        if (m == 2) {
            r *= 3;
        } else {
            r *= (seq_t)(m - 1);
            r *= (seq_t)(m - 1);
            r *= (seq_t)m;
        }
    }
    return r;
}
