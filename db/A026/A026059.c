/*
 * A026059  a(n) = (d(n)-r(n))/5, where d = A026057 and r is the periodic
 *          sequence with fundamental period (1,0,3,1,0).
 * https://oeis.org/A026059
 *
 * Offset:    4    (a(4) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (d(n) - r(n))/5, d(n) = n*(n^2+12*n-25)/6 (A026057), r(n)
 *            = (0,3,1,0,1)[n mod 5]
 * Range:     u8 n <= 9, u16 n <= 60, u32 n <= 60, u64 n <= 60, u128 n <= 60,
 *            big any n
 * Validated: partial, pass, 57 terms through n = 60 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A026059_d(idx_t n)
{
    seq_t f[3];
    int i, done3 = 0, done2 = 0;
    seq_t sn = (seq_t)n;
    seq_t res;
    f[0] = sn - 1;
    f[1] = sn;
    f[2] = sn + 1;
    /* divide by 3 */
    for (i = 0; i < 3 && !done3; i++) {
        if (f[i] % 3 == 0) { f[i] /= 3; done3 = 1; }
    }
    /* divide by 2 */
    for (i = 0; i < 3 && !done2; i++) {
        if (f[i] % 2 == 0) { f[i] /= 2; done2 = 1; }
    }
    res = f[0] * f[1] * f[2];               /* C(n+1,3) */
    res += (seq_t)2 * sn * (sn - 2);
    return res;
}

seq_t a(idx_t n)
{
    static const int r[5] = {0, 3, 1, 0, 1};
    seq_t d = A026059_d(n);
    return (d - (seq_t)r[(int)(n % 5)]) / 5;
}
