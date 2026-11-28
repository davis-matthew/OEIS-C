/*
 * A343763  Common prime factors of A007663(183)/1093 and A007663(490)/3511.
 * https://oeis.org/A343763
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, fini, full
 * Formula:   a(n) = n-th smallest prime dividing 2^gcd(1092,3510)-1 = 2^78-1,
 *            i.e. the primes dividing both (2^1092-1)/1093^2 and
 *            (2^3510-1)/3511^2 (found by trial division of 2^78-1; sequence
 *            is finite with 7 terms)
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 7, u64 n <= 7, u128 n <= 7,
 *            big any n
 * Validated: partial, pass, 7 terms through n = 7 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    unsigned __int128 m = (((unsigned __int128)1) << 78) - 1;
    idx_t cnt = 0;
    unsigned __int128 d;
    if (n == 0) return (seq_t)0;
    for (d = 2; d * d <= m; d += (d == 2 ? 1 : 2)) {
        if (m % d == 0) {
            while (m % d == 0) m /= d;
            cnt++;
            if (cnt == n) return (seq_t)d;
        }
    }
    if (m > 1) {
        cnt++;
        if (cnt == n) return (seq_t)m;
    }
    return (seq_t)0;
}
