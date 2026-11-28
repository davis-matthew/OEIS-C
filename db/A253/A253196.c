/*
 * A253196  Irregular array read by rows. T(n,k) is the number of divisors d
 *          of n such that k^2 is the greatest square that divides d, n>=1,
 *          1<=k<=A000188(n).
 * https://oeis.org/A253196
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   T(n,k) = 0 if k^2 does not divide n, else 2^omega(n/k^2); a(N) =
 *            T(n,k) where N indexes the rows, row n having A000188(n) entries
 * Range:     u8 n <= 19276, u16 n <= 19276, u32 n <= 19276, u64 n <= 19276,
 *            u128 n <= 19276, big any n
 * Validated: full, pass, 19276 terms through n = 19276 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A253196_sqrtpart(uint64_t m)
{
    uint64_t r = 1, p;
    for (p = 2; p <= m / p; p += (p == 2 ? 1 : 2)) {
        if (m % p == 0) {
            unsigned e = 0;
            while (m % p == 0) {
                m /= p;
                e++;
            }
            while (e >= 2) {
                r *= p;
                e -= 2;
            }
        }
    }
    return r;
}

static unsigned A253196_omega(uint64_t m)
{
    unsigned c = 0;
    uint64_t p;
    for (p = 2; p <= m / p; p += (p == 2 ? 1 : 2)) {
        if (m % p == 0) {
            c++;
            while (m % p == 0) m /= p;
        }
    }
    if (m > 1) c++;
    return c;
}

seq_t a(idx_t N)
{
    uint64_t rem = (uint64_t)N;
    uint64_t n = 1, k = 1;
    if (rem == 0) return 0;
    for (;; n++) {
        uint64_t r = A253196_sqrtpart(n);
        if (rem <= r) {
            k = rem;
            break;
        }
        rem -= r;
    }
    {
        uint64_t k2 = k * k;
        unsigned w, i;
        seq_t res = 1;
        if (n % k2 != 0) return 0;
        w = A253196_omega(n / k2);
        for (i = 0; i < w; i++) res *= 2;
        return res;
    }
}
