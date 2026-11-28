/*
 * A143320  Triangle read by rows, A000012 * A143317; 1<=k<=n.
 * https://oeis.org/A143320
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, tabl
 * Formula:   T(n,k) = mu(k) * Sum_{j=1..floor(n/k)} sigma(j) =
 *            mu(k)*A024916(floor(n/k)), read by rows, 1<=k<=n
 * Range:     i8 n <= 78, i16 n <= 78, i32 n <= 78, i64 n <= 78, i128 n <= 78,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 78 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A143320_mu(idx_t n)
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

static seq_t A143320_sigsum(idx_t m)
{
    seq_t res = 0;
    for (idx_t k = 1; k <= m; ++k) {
        res += (seq_t)k * (seq_t)(m / k);
    }
    return res;
}

seq_t a(idx_t n)
{
    /* find row r: smallest r with r(r+1)/2 >= n */
    idx_t lo = 1, hi = 6000000000ULL;
    while (lo < hi) {
        idx_t mid = lo + (hi - lo) / 2;
        if (mid * (mid + 1) / 2 >= n) hi = mid;
        else lo = mid + 1;
    }
    idx_t r = lo;
    idx_t k = n - (r - 1) * r / 2;
    int m = A143320_mu(k);
    if (m == 0) return (seq_t)0;
    seq_t s = A143320_sigsum(r / k);
    return (m > 0) ? s : (seq_t)0 - s;
}
