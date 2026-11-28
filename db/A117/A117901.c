/*
 * A117901  Inverse of number triangle A117898.
 * https://oeis.org/A117901
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, sign, tabl
 * Formula:   T(n,k) = [x^n y^k]
 *            (2x^6*y^2+x^5*y*(2-y)+4x^4*(1-y)-x^3*(2y^2-3y+4)+x^2*y*(y-2)+x*(y-1)+1)/((1-4x^3)(1-x^3*y^3));
 *            a(r*(r+1)/2+k) = T(r,k)
 * Range:     i8 n <= 78, i16 n <= 90, i32 n <= 90, i64 n <= 90, i128 n <= 90,
 *            big any n
 * Validated: partial, pass, 91 terms through n = 90 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    /* numerator terms: x^ea * y^eb * c */
    static const int TA[12] = {6, 5, 5, 4, 4, 3, 3, 3, 2, 2, 1, 1};
    static const int TB[12] = {2, 1, 2, 0, 1, 2, 1, 0, 2, 1, 1, 0};
    static const int TC[12] = {2, 2, -1, 4, -4, -2, 3, -4, 1, -2, 1, -1};

    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) ++r;
    idx_t k = n - r * (r + 1) / 2;

    seq_t total = 0;
    /* constant term 1 */
    {
        /* a=0,b=0,c=1 */
        long long dk = (long long)k;
        long long dn = (long long)r;
        if (dk % 3 == 0 && dn - dk >= 0 && (dn - dk) % 3 == 0) {
            long long i = (dn - dk) / 3;
            seq_t p = 1;
            for (long long t = 0; t < i; ++t) p *= 4;
            total += p;
        }
    }
    for (int t = 0; t < 12; ++t) {
        long long dk = (long long)k - TB[t];
        long long dn = (long long)r - TA[t];
        if (dk < 0 || dk % 3 != 0) continue;
        dn -= dk;
        if (dn < 0 || dn % 3 != 0) continue;
        long long i = dn / 3;
        seq_t p = 1;
        for (long long s = 0; s < i; ++s) p *= 4;
        total += p * (seq_t)TC[t];
    }
    return total;
}
