/*
 * A208546  Expansion of f(-x^29, x^31) + x * f(-x^19, x^41) - x^3 * f(-x^11,
 *          x^49) + x^7 * f(x, -x^59) in powers of x where f() is Ramanujan's
 *          two-variable theta function.
 * https://oeis.org/A208546
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   G.f. = Sum_{k in Z} (-1)^floor(k/4) * x^(3*k*(5*k+1)/2) *
 *            (x^(4*k+1) + x^(-16*k+7)); sum over k with |k| <= about
 *            sqrt(n)/2 + 20
 * Range:     i8 n <= 2500, i16 n <= 2500, i32 n <= 2500, i64 n <= 2500,
 *            i128 n <= 2500, big any n
 * Validated: full, pass, 2501 terms through n = 2500 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static long long A208546_floordiv4(long long k)
{
    return k >= 0 ? k / 4 : -((-k + 3) / 4);
}

seq_t a(idx_t n)
{
    unsigned long long s = 0;
    while (s * s <= (unsigned long long)n) s++;
    long long K = (long long)(s / 2) + 20;
    __int128 target = (__int128)n;
    long long total = 0;
    for (long long k = -K; k <= K; k++) {
        __int128 base = (__int128)3 * k * (5 * (__int128)k + 1) / 2;
        long long fl = A208546_floordiv4(k);
        int neg = (int)(fl & 1);
        int c = 0;
        if (base + 4 * (__int128)k + 1 == target) c++;
        if (base - 16 * (__int128)k + 7 == target) c++;
        if (c) total += neg ? -c : c;
    }
    return (seq_t)total;
}
