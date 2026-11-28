/*
 * A327202  a(n) = [(2n+2)r] - [(n+2)r] - [nr], where [ ] = floor and r =
 *          (1+sqrt(5))/2.
 * https://oeis.org/A327202
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = F(2n+2) - F(n+2) - F(n), F(k) = floor(k*phi) = (k + isqrt(5k^2))/2
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* floor(k*phi) = floor((k + sqrt(5k^2))/2) = (k + isqrt(5k^2)) / 2 exactly,
   since sqrt(5k^2) is irrational for k > 0 */
static uint64_t fphi(uint64_t k)
{
    unsigned __int128 v = (unsigned __int128)5 * k * k;
    uint64_t r = 0;
    for (uint64_t b = (uint64_t)1 << 63; b; b >>= 1) {
        unsigned __int128 t = (unsigned __int128)(r + b) * (r + b);
        if (t <= v) r += b;
    }
    return (uint64_t)(((unsigned __int128)k + r) / 2);
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    return (seq_t)(fphi(2 * m + 2) - fphi(m + 2) - fphi(m));
}
