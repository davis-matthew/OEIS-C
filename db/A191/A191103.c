/*
 * A191103  Positions of 0 in A190893.
 * https://oeis.org/A191103
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 with floor(3*e*k) = 3*floor(e*k), i.e.
 *            frac(k*e) < 1/3 (search using 128-bit fixed-point frac(e))
 * Range:     u8 n <= 72, u16 n <= 72, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 72 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

typedef unsigned __int128 a191103_u128;

static a191103_u128 A191103_frac_e(void)
{
    /* frac(e) = sum_{k>=2} 1/k!, in units of 2^-128 */
    a191103_u128 t = (a191103_u128)1 << 127;
    a191103_u128 s = 0;
    unsigned k = 2;
    while (t != 0) {
        s += t;
        k++;
        t /= k;
    }
    return s;
}

seq_t a(idx_t n)
{
    static int init = 0;
    static a191103_u128 E = 0, THIRD = 0;
    if (!init) {
        E = A191103_frac_e();
        THIRD = (~(a191103_u128)0) / 3;
        init = 1;
    }
    idx_t count = 0;
    idx_t k = 0;
    a191103_u128 f = 0;
    while (count < n) {
        k++;
        f += E; /* wraps mod 2^128: frac(k*e) */
        if (f <= THIRD) count++;
    }
    return (seq_t)k;
}
