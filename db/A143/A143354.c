/*
 * A143354  Triangle read by rows, (A051731)^4 * A128407, 1<=k<=n.
 * https://oeis.org/A143354
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  tabl, sign
 * Formula:   T(n,k) = mu(k)*d_4(n/k) if k divides n, else 0 (row n, 1<=k<=n),
 *            where d_4 = A007426 and mu = A008683; a(m) is read row by row
 *            from the triangle
 * Range:     i8 n <= 91, i16 n <= 91, i32 n <= 91, i64 n <= 91, i128 n <= 91,
 *            big any n
 * Validated: partial, pass, 91 terms through n = 91 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A143354_mu(uint64_t m)
{
    int cnt = 0;
    for (uint64_t p = 2; p <= m / p; p++) {
        if (m % p == 0) {
            m /= p;
            if (m % p == 0) return 0;
            cnt++;
        }
    }
    if (m > 1) cnt++;
    return (cnt & 1) ? -1 : 1;
}

static seq_t A143354_d4(uint64_t m)
{
    seq_t res = 1;
    for (uint64_t p = 2; p <= m / p; p++) {
        if (m % p == 0) {
            uint64_t e = 0;
            while (m % p == 0) { m /= p; e++; }
            seq_t t = (seq_t)(1 + e);
            t *= (seq_t)(2 + e);
            t *= (seq_t)(3 + e);
            t /= 6;
            res *= t;
        }
    }
    if (m > 1) res *= 4;
    return res;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    uint64_t lo = 1, hi = 6200000000ULL;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        unsigned __int128 cum = (unsigned __int128)mid * (mid + 1) / 2;
        if (cum >= N) hi = mid;
        else lo = mid + 1;
    }
    uint64_t r = lo;
    uint64_t before = (uint64_t)((unsigned __int128)r * (r - 1) / 2);
    uint64_t k = N - before;
    if (r % k != 0) return (seq_t)0;
    int mu = A143354_mu(k);
    if (mu == 0) return (seq_t)0;
    seq_t v = A143354_d4(r / k);
    return mu > 0 ? v : (seq_t)(-v);
}
