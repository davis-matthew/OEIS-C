/*
 * A344768  a(n) = n - A344767(n); Möbius transform of A344765.
 * https://oeis.org/A344768
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(n) = n - Sum_{d|n} mu(n/d)*A011772(d), A011772 by search
 * Range:     u8 n <= 128, u16 n <= 16384, u32 n <= 16384, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A344768_mu(idx_t n)
{
    if (n == 1) return 1;
    idx_t tmp = n;
    int cnt = 0;
    for (idx_t p = 2; p <= tmp / p; ++p) {
        if (tmp % p == 0) {
            ++cnt;
            tmp /= p;
            if (tmp % p == 0) return 0;
        }
    }
    if (tmp > 1) ++cnt;
    return (cnt & 1) ? -1 : 1;
}

static seq_t A344768_A011772(idx_t n)
{
    seq_t N = (seq_t)n;
    seq_t limit = N * 2;
    for (seq_t m = 1; m < limit; ++m) {
        seq_t x = m, y = m + 1;
        if (x % 2 == 0) x /= 2; else y /= 2;
        if (((x % N) * (y % N)) % N == 0)
            return m;
    }
    return limit - 1;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    seq_t pos = 0, neg = 0;
    for (idx_t d = 1; d <= n / d; ++d) {
        if (n % d != 0) continue;
        idx_t e = n / d;
        int mu = A344768_mu(e);
        if (mu != 0) {
            seq_t v = A344768_A011772(d);
            if (mu > 0) pos += v; else neg += v;
        }
        if (e != d) {
            mu = A344768_mu(d);
            if (mu != 0) {
                seq_t v = A344768_A011772(e);
                if (mu > 0) pos += v; else neg += v;
            }
        }
    }
    /* a(n) = n - (pos - neg) */
    return (seq_t)n + neg - pos;
}
