/*
 * A049628  a(n) = Sum_{i=0..n} T(i,n-i) where T is A049627.
 * https://oeis.org/A049628
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=0..n} T(i,n-i), T(i,j) = 1 + [i>0] + [j>0] +
 *            Sum_{k=1..min(i,j)} mu(k)*floor(i/k)*floor(j/k)
 * Range:     u8 n <= 12, u16 n <= 47, u32 n <= 47, u64 n <= 47, u128 n <= 47,
 *            big any n
 * Validated: partial, pass, 48 terms through n = 47 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A049628_mu(idx_t k)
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
    seq_t base = (n == 0) ? (seq_t)1 : (seq_t)3 * (seq_t)n + (seq_t)1;
    seq_t pos = 0, neg = 0;
    for (idx_t k = 1; k <= n / 2; ++k) {
        int mu = A049628_mu(k);
        if (mu == 0) continue;
        seq_t s = 0;
        for (idx_t i = k; i + k <= n; ++i) {
            s += (seq_t)(i / k) * (seq_t)((n - i) / k);
        }
        if (mu > 0) pos += s; else neg += s;
    }
    return base + pos - neg;
}
