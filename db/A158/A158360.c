/*
 * A158360  a(n) = A145511(n) - A145501(n).
 * https://oeis.org/A158360
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A145511(n) - A145501(n); both multiplicative, differing
 *            only at the prime 2: A145511(2^e)=3(e-1)e+1,
 *            A145501(2^e)=3(e-2)(e-1)+7 (e>1), =3 (e=1), =1 (e=0); odd p^e:
 *            (e+1)(e+2)/2. So a(n) = (product over odd p^e || n of
 *            (e+1)(e+2)/2) * (A145511(2^v) - A145501(2^v)), v = v_2(n)
 * Range:     i8 n <= 479, i16 n <= 65537, i32 n <= 65537, i64 n <= 65537,
 *            i128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n < 1) return 0;

    idx_t m = n;
    idx_t v = 0;
    while ((m & 1) == 0) { m >>= 1; ++v; }

    seq_t f511 = (seq_t)3 * ((seq_t)v - 1) * (seq_t)v + 1;
    seq_t f501;
    if (v == 0) f501 = 1;
    else if (v == 1) f501 = 3;
    else f501 = (seq_t)3 * ((seq_t)v - 2) * ((seq_t)v - 1) + 7;

    seq_t diff = f511 - f501;
    if (diff == 0) return 0;

    seq_t result = 1;
    for (idx_t p = 3; p <= m / p; p += 2) {
        if (m % p == 0) {
            idx_t e = 0;
            while (m % p == 0) { m /= p; ++e; }
            result *= ((seq_t)(e + 1) * (seq_t)(e + 2)) / 2;
        }
    }
    if (m > 1) result *= 3;

    return result * diff;
}
