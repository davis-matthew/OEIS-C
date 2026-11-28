/*
 * A143312  Triangle read by rows, A054525 * A143311, 1<=k<=n.
 * https://oeis.org/A143312
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = k*J_2(n/k) if k divides n, else 0 (J_2 = A007434,
 *            Jordan totient); a(n) = T(r,k) reading the triangle by rows
 * Range:     u8 n <= 91, u16 n <= 91, u32 n <= 91, u64 n <= 91, u128 n <= 91,
 *            big any n
 * Validated: partial, pass, 91 terms through n = 91 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A143312_J2(idx_t m)
{
    seq_t result = 1;
    idx_t t = m;
    for (idx_t p = 2; p * p <= t; p++) {
        if (t % p == 0) {
            seq_t ps = (seq_t)p;
            seq_t term = ps * ps - 1;
            t /= p;
            while (t % p == 0) {
                t /= p;
                term *= ps * ps;
            }
            result *= term;
        }
    }
    if (t > 1) {
        seq_t ps = (seq_t)t;
        result *= (ps * ps - 1);
    }
    return result;
}

seq_t a(idx_t n)
{
    idx_t r = 1;
    while ((r * (r + 1)) / 2 < n)
        ++r;
    idx_t k = n - (r * (r - 1)) / 2;
    if (r % k != 0)
        return (seq_t)0;
    return (seq_t)k * A143312_J2(r / k);
}
