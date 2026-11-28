/*
 * A333847  a(n) = A063514(A028982(n)).
 * https://oeis.org/A333847
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A063514(A028982(n)) = sigma(m) mod phi(m), where m is the
 *            n-th term of the sorted union of squares and twice squares
 * Range:     u8 n <= 41, u16 n <= 661, u32 n <= 5000, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 5000 terms through n = 5000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A333847_sq2(uint64_t n)
{
    uint64_t i = 1, j = 1, sq = 1, tsq = 2, res = 0, cnt = 0;
    while (cnt < n) {
        if (sq <= tsq) {
            res = sq;
            ++i;
            sq = i * i;
        } else {
            res = tsq;
            ++j;
            tsq = 2 * j * j;
        }
        ++cnt;
    }
    return res;
}

seq_t a(idx_t n)
{
    if (n < 1)
        return (seq_t)0;

    uint64_t m = A333847_sq2((uint64_t)n);
    unsigned __int128 phi = 1, sigma = 1;

    for (uint64_t p = 2; p <= m / p; ++p) {
        if (m % p == 0) {
            unsigned __int128 sum = 1, pw = 1;
            while (m % p == 0) {
                m /= p;
                pw *= p;
                sum += pw;
            }
            sigma *= sum;
            phi *= (pw / p) * (p - 1);
        }
    }
    if (m > 1) {
        sigma *= (unsigned __int128)(m + 1);
        phi *= (unsigned __int128)(m - 1);
    }
    return (seq_t)(sigma % phi);
}
