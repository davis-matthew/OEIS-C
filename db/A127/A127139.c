/*
 * A127139  Inverse triangle of A126988.
 * https://oeis.org/A127139
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  tabl, sign
 * Formula:   T(n,k) = (n/k)*mu(n/k) if k divides n, else 0 (inverse of
 *            A126988 triangle); a(n) is the triangle read by rows
 * Range:     i8 n <= 55, i16 n <= 55, i32 n <= 55, i64 n <= 55, i128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A127139_mu_times(idx_t q)
{
    seq_t sign = 1;
    idx_t t = q;
    if ((t & 1) == 0) {
        t >>= 1;
        if ((t & 1) == 0) return 0;
        sign = -sign;
    }
    for (idx_t p = 3; p <= t / p; p += 2) {
        if (t % p == 0) {
            t /= p;
            if (t % p == 0) return 0;
            sign = -sign;
        }
    }
    if (t > 1) sign = -sign;
    return (seq_t)q * sign;
}

seq_t a(idx_t n)
{
    idx_t low = 1, high = n;
    while (low < high) {
        idx_t mid = low + (high - low) / 2;
        unsigned __int128 tri = (unsigned __int128)mid * (mid + 1) / 2;
        if (tri >= n)
            high = mid;
        else
            low = mid + 1;
    }
    idx_t r = low;
    unsigned __int128 prev = (unsigned __int128)(r - 1) * r / 2;
    idx_t c = n - (idx_t)prev;
    if (c == 0 || r % c != 0)
        return 0;
    return A127139_mu_times(r / c);
}
