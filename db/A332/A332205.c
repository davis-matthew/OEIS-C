/*
 * A332205  a(n) is the imaginary part of f(n) defined by f(0) = 0, and f(n+1)
 *          = f(n) + g((1+i)^(A065359(n) mod 8)) (where g(z) = z/gcd(Re(z),
 *          Im(z)) and i denotes the imaginary unit).
 * https://oeis.org/A332205
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, look, base
 * Formula:   a(n) = Sum_{k=0..n-1} Im(g((1+i)^(A065359(k) mod 8))), with g(z)
 *            = z/gcd(Re(z),Im(z)); the imaginary parts for exponent 0..7 are
 *            0,1,1,1,0,-1,-1,-1
 * Range:     u8 n <= 1503, u16 n <= 16384, u32 n <= 16384, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16385 terms through n = 16384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static long long A065359_s(idx_t n)
{
    long long res = 0;
    long long sign = 1;
    while (n) {
        if (n & 1)
            res += sign;
        sign = -sign;
        n >>= 1;
    }
    return res;
}

seq_t a(idx_t n)
{
    static const int im[8] = {0, 1, 1, 1, 0, -1, -1, -1};
    long long total = 0;
    for (idx_t k = 0; k < n; k++) {
        long long s = A065359_s(k);
        int m = (int)(((s % 8) + 8) % 8);
        total += im[m];
    }
    return (seq_t)total;
}
