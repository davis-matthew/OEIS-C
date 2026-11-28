/*
 * A334203  a(n) = A064097(A032742(n)).
 * https://oeis.org/A334203
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A064097(A032742(n)) = A064097(n/spf(n)); A064097(1)=0,
 *            A064097(p)=1+A064097(p-1) for prime p, completely additive on
 *            products
 * Range:     u8 n <= 65537, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t qlog(uint64_t m)
{
    if (m <= 1) return (seq_t)0;
    seq_t sum = 0;
    uint64_t t = m;
    for (uint64_t p = 2; p <= t / p; p += (p == 2 ? 1 : 2)) {
        if (t % p == 0) {
            unsigned e = 0;
            while (t % p == 0) { t /= p; ++e; }
            sum += (seq_t)e * ((seq_t)1 + qlog(p - 1));
        }
    }
    if (t > 1) {
        if (t == m) return (seq_t)1 + qlog(m - 1); /* m itself prime */
        sum += (seq_t)1 + qlog(t - 1);
    }
    return sum;
}

seq_t a(idx_t n)
{
    uint64_t nn = (uint64_t)n;
    if (nn <= 1) return (seq_t)0;
    uint64_t spf = nn;
    if (nn % 2 == 0) spf = 2;
    else {
        for (uint64_t d = 3; d <= nn / d; d += 2)
            if (nn % d == 0) { spf = d; break; }
    }
    return qlog(nn / spf);
}
