/*
 * A127627  Triangle T(n,k) = A054525(n,k)*A018804(k), read by rows 1<=k<=n.
 * https://oeis.org/A127627
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  tabl, easy, sign
 * Formula:   T(n,k) = mu(n/k)*A018804(k) if k divides n, else 0 (1<=k<=n),
 *            read by rows; A018804(m) = Sum_{j=1..m} gcd(j,m) is
 *            multiplicative with A018804(p^e) = p^(e-1)*((e+1)*p - e)
 * Range:     i8 n <= 78, i16 n <= 78, i32 n <= 78, i64 n <= 78, i128 n <= 78,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 78 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A127627_mobius(idx_t m)
{
    int cnt = 0;
    idx_t p;
    if (m == 1) return 1;
    for (p = 2; p <= m / p; ++p) {
        if (m % p == 0) {
            m /= p;
            if (m % p == 0) return 0;
            ++cnt;
        }
    }
    if (m > 1) ++cnt;
    return (cnt & 1) ? -1 : 1;
}

static seq_t A127627_pillai(idx_t m)
{
    seq_t res = 1;
    idx_t p;
    for (p = 2; p <= m / p; ++p) {
        if (m % p == 0) {
            int e = 0;
            seq_t pe1 = 1;
            while (m % p == 0) {
                m /= p;
                if (e > 0) pe1 *= (seq_t)p;
                ++e;
            }
            res *= pe1 * (((seq_t)e + 1) * (seq_t)p - (seq_t)e);
        }
    }
    if (m > 1) res *= (seq_t)(2 * m - 1);
    return res;
}

seq_t a(idx_t n)
{
    idx_t r = 1, prev, c;
    int mu;
    while (r * (r + 1) / 2 < n) ++r;
    prev = r * (r - 1) / 2;
    c = n - prev;
    if (r % c != 0) return (seq_t)0;
    mu = A127627_mobius(r / c);
    if (mu == 0) return (seq_t)0;
    return (seq_t)mu * A127627_pillai(c);
}
