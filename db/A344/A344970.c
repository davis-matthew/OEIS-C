/*
 * A344970  a(n) = A011772(n) / gcd(A011772(n), A344875(n)).
 * https://oeis.org/A344970
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, frac
 * Formula:   a(n) = A011772(n) / gcd(A011772(n), A344875(n)); A011772 by
 *            search for the smallest m with n | m(m+1)/2, A344875
 *            multiplicative with a(2^e)=2^(e+1)-1, a(p^e)=p^e-1
 * Range:     u8 n <= 129, u16 n <= 16384, u32 n <= 16384, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A344970_t(idx_t n)
{
    seq_t N = (seq_t)n;
    seq_t limit = N * 2;
    for (seq_t m = 1; m < limit; ++m) {
        seq_t x, y;
        if (m % 2 == 0) { x = m / 2; y = m + 1; }
        else            { x = m;     y = (m + 1) / 2; }
        if (((x % N) * (y % N)) % N == 0) return m;
    }
    return limit - 1;
}

static seq_t A344970_f(idx_t n)
{
    seq_t ans = 1;
    uint64_t tmp = (uint64_t)n;
    for (uint64_t p = 2; p * p <= tmp; p += (p == 2 ? 1 : 2)) {
        if (tmp % p == 0) {
            unsigned e = 0;
            seq_t pw = 1;
            while (tmp % p == 0) { tmp /= p; ++e; pw *= p; }
            if (p == 2) ans *= (pw * 2 - 1);
            else ans *= (pw - 1);
        }
    }
    if (tmp > 1) {
        if (tmp == 2) ans *= 3;
        else ans *= (seq_t)(tmp - 1);
    }
    return ans;
}

static seq_t A344970_gcd(seq_t x, seq_t y)
{
    while (y != 0) {
        seq_t r = x % y;
        x = y;
        y = r;
    }
    return x;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    seq_t t = A344970_t(n);
    seq_t g = A344970_gcd(t, A344970_f(n));
    return t / g;
}
