/*
 * A259029  Partial sums of A259024.
 * https://oeis.org/A259029
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, easy
 * Formula:   a(n) = Sum_{k=1..n} A259024(k), where A259024 is multiplicative
 *            with a(2^e) = (1+(-1)^e)/2, a(3) = -1, a(3^e) = 0 for e>1,
 *            a(p^e) = 1 if p == 1 (mod 6), a(p^e) = (-1)^e if p == 5 (mod 6)
 * Range:     i8 n <= 10000, i16 n <= 10000, i32 n <= 10000, i64 n <= 10000,
 *            i128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A259024_a(idx_t n)
{
    if (n == 1)
        return (seq_t)1;

    seq_t result = (seq_t)1;
    idx_t tmp = n;

    int exp2 = 0;
    while ((tmp & 1) == 0) {
        exp2++;
        tmp >>= 1;
    }
    if (exp2 & 1)
        return (seq_t)0;

    for (idx_t p = 3; p <= tmp / p; p += 2) {
        if ((tmp % p) == 0) {
            int ex = 0;
            while ((tmp % p) == 0) {
                tmp /= p;
                ex++;
            }
            if (p == 3) {
                if (ex == 1)
                    result = -result;
                else
                    return (seq_t)0;
            } else if (p % 6 == 5) {
                if (ex & 1)
                    result = -result;
            }
        }
    }

    if (tmp > 1) {
        if (tmp == 3) {
            result = -result;
        } else if (tmp % 6 == 5) {
            result = -result;
        }
    }

    return result;
}

seq_t a(idx_t n)
{
    seq_t s = (seq_t)0;
    for (idx_t k = 1; k <= n; k++)
        s += A259024_a(k);
    return s;
}
