/*
 * A049633  a(n) = T(n,n+1), array T as in A049627.
 * https://oeis.org/A049633
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n,n+1) = 1 + [n>0] + 1 + Sum_{k=1..n}
 *            mu(k)*floor(n/k)*floor((n+1)/k), with a(0) = 2
 * Range:     u8 n <= 19, u16 n <= 51, u32 n <= 51, u64 n <= 51, u128 n <= 51,
 *            big any n
 * Validated: partial, pass, 52 terms through n = 51 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A049633_mu(idx_t k)
{
    int cnt = 0;
    idx_t m = k;
    for (idx_t p = 2; p * p <= m; ++p) {
        if (m % p == 0) {
            m /= p;
            if (m % p == 0) return 0;
            ++cnt;
        }
    }
    if (m > 1) ++cnt;
    return (cnt & 1) ? -1 : 1;
}

seq_t a(idx_t n)
{
    seq_t pos = 2;
    if (n > 0) pos += 1;
    seq_t neg = 0;
    for (idx_t k = 1; k <= n; ++k) {
        int mu = A049633_mu(k);
        if (mu == 0) continue;
        seq_t t = (seq_t)(n / k) * (seq_t)((n + 1) / k);
        if (mu > 0) pos += t;
        else neg += t;
    }
    return pos - neg;
}
