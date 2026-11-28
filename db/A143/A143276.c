/*
 * A143276  Triangle read by rows: A054525 * A054523 as infinite lower
 *          triangular matrices.
 * https://oeis.org/A143276
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = A007431(n/k) if k divides n, else 0 (Moebius transform
 *            of A054523); A007431(m) = Sum_{d|m} phi(d)*mu(m/d),
 *            multiplicative with a(p)=p-2, a(p^e)=(p-1)^2*p^(e-2) for e>1;
 *            triangle read by rows
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A143276_f(idx_t m)
{
    seq_t result = 1;
    idx_t t = m;
    for (idx_t p = 2; p <= t / p; p++) {
        if (t % p == 0) {
            idx_t e = 0;
            while (t % p == 0) {
                e++;
                t /= p;
            }
            seq_t ps = (seq_t)p;
            seq_t c;
            if (e == 1) {
                c = ps - 2;
            } else {
                c = (ps - 1) * (ps - 1);
                for (idx_t i = 2; i < e; i++)
                    c *= ps;
            }
            result *= c;
        }
    }
    if (t > 1)
        result *= ((seq_t)t - 2);
    return result;
}

seq_t a(idx_t n)
{
    if (n == 0)
        return 0;
    /* smallest r with r(r+1)/2 >= n */
    idx_t lo = 1, hi = (idx_t)1 << 32;
    while (lo < hi) {
        idx_t mid = lo + (hi - lo) / 2;
        if (mid * (mid + 1) / 2 >= n)
            hi = mid;
        else
            lo = mid + 1;
    }
    idx_t r = lo;
    idx_t c = n - r * (r - 1) / 2;
    if (r % c != 0)
        return 0;
    return A143276_f(r / c);
}
