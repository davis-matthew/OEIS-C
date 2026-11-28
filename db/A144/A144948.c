/*
 * A144948  The band of primes in rows of A144912 interpreted as binary
 *          numbers, with primes as ones, composites and two as zeros and
 *          ignoring odd bases, taking the least significant bit from base
 *          two.
 * https://oeis.org/A144948
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  base, easy, nonn
 * Formula:   a(n) = Sum_{k>=1, 2k<=n} [ |dm_num(2k,n)| is prime ] * 2^(k-1),
 *            where dm_num(b,n) = 2*(base-b digit sum of n) - (number of
 *            base-b digits of n)*(b-1) (A144912); primes give bit 1, all else
 *            (including 2? no: |value|=2 is prime but see code) bit 0
 * Range:     u8 n <= 99, u16 n <= 99, u32 n <= 99, u64 n <= 99, u128 n <= 99,
 *            big any n
 * Validated: partial, pass, 98 terms through n = 99 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A144948_isp(long long v)
{
    if (v < 3) return false;   /* 2 counts as zero per the definition */
    if (v % 2 == 0) return false;
    for (long long d = 3; d * d <= v; d += 2)
        if (v % d == 0) return false;
    return true;
}

seq_t a(idx_t n)
{
    seq_t res = 0;
    seq_t p = 1;
    for (idx_t b = 2; b <= n; b += 2) {
        long long s = 0, dg = 0;
        idx_t t = n;
        while (t > 0) {
            s += (long long)(t % b);
            t /= b;
            dg++;
        }
        long long v = 2 * s - dg * (long long)(b - 1);
        if (v < 0) v = -v;
        if (A144948_isp(v)) res += p;
        p = p * 2;
    }
    return res;
}
