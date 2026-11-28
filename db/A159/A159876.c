/*
 * A159876  Inverse Mobius transform of the rabbit sequence, A051731 *
 *          A005614.
 * https://oeis.org/A159876
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{d|n} b(d), where b(d) = A005614(d-1) =
 *            floor((d+1)*u) - floor(d*u), u = (sqrt(5)-1)/2
 * Range:     u8 n <= 74, u16 n <= 74, u32 n <= 74, u64 n <= 74, u128 n <= 74,
 *            big any n
 * Validated: partial, pass, 74 terms through n = 74 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static unsigned A159876_rabbit(idx_t d)
{
    /* b(d) = A005614(d-1), u ~ 1597/2584 */
    unsigned __int128 x = (unsigned __int128)d;
    unsigned __int128 f1 = (x * 1597ULL) / 2584ULL;
    unsigned __int128 f2 = ((x + 1) * 1597ULL) / 2584ULL;
    return (unsigned)(f2 - f1);
}

seq_t a(idx_t n)
{
    seq_t s = 0;
    idx_t i;
    for (i = 1; i <= n / i; i++) {
        if (n % i == 0) {
            s += (seq_t)A159876_rabbit(i);
            idx_t j = n / i;
            if (j != i)
                s += (seq_t)A159876_rabbit(j);
        }
    }
    return s;
}
