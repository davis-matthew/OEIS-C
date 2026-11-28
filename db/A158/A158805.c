/*
 * A158805  a(3n) = A145511(n+1). a(3n+1) = A145501(n+1). a(3n+2)
 *          =A145444(n+1).
 * https://oeis.org/A158805
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(3n)=A145511(n+1), a(3n+1)=A145501(n+1), a(3n+2)=A145444(n+1);
 *            all multiplicative with a(p^e)=(e+1)(e+2)/2 for odd p, and
 *            2-part: A145511: 3(e-1)e+1; A145501: 3 if e=1, 3(e-2)(e-1)+7 if
 *            e>1; A145444: 3(e-1)e+3 (e>0)
 * Range:     u8 n <= 93, u16 n <= 93, u32 n <= 93, u64 n <= 93, u128 n <= 93,
 *            big any n
 * Validated: partial, pass, 94 terms through n = 93 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t m = n / 3 + 1;
    int r = (int)(n % 3);
    seq_t result = 1;
    idx_t e2 = 0;

    while (m % 2 == 0) {
        m /= 2;
        ++e2;
    }

    if (e2 > 0) {
        seq_t e = (seq_t)e2;
        seq_t t;
        if (r == 0) {
            t = (seq_t)3 * (e - 1) * e + 1;
        } else if (r == 1) {
            if (e2 == 1) t = 3;
            else t = (seq_t)3 * (e - 2) * (e - 1) + 7;
        } else {
            t = (seq_t)3 * (e - 1) * e + 3;
        }
        result *= t;
    }

    for (idx_t p = 3; p * p <= m; p += 2) {
        if (m % p == 0) {
            idx_t e = 0;
            while (m % p == 0) {
                m /= p;
                ++e;
            }
            result *= ((seq_t)(e + 1) * (seq_t)(e + 2)) / 2;
        }
    }
    if (m > 1) result *= 3;

    return result;
}
