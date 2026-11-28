/*
 * A129691  Inverse of A054523.
 * https://oeis.org/A129691
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  tabl, sign
 * Formula:   T(n,k) = A023900(n/k) if k | n, else 0, read by rows; A023900(m)
 *            = Product_{p|m} (1-p)
 * Range:     i8 n <= 1275, i16 n <= 1275, i32 n <= 1275, i64 n <= 1275,
 *            i128 n <= 1275, big any n
 * Validated: full, pass, 1275 terms through n = 1275 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A129691_tri(idx_t r)
{
    return (r % 2 == 0) ? (r / 2) * (r + 1) : r * ((r + 1) / 2);
}

static seq_t A129691_dinv(idx_t m)
{
    seq_t res = 1;
    if (m % 2 == 0) {
        res *= -1;
        while (m % 2 == 0) m /= 2;
    }
    for (idx_t p = 3; p <= m / p; p += 2) {
        if (m % p == 0) {
            res *= ((seq_t)1 - (seq_t)p);
            while (m % p == 0) m /= p;
        }
    }
    if (m > 1)
        res *= ((seq_t)1 - (seq_t)m);
    return res;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    /* smallest r with r(r+1)/2 >= n */
    idx_t lo = 1, hi = n;
    if (hi > (idx_t)6074000999ULL) hi = (idx_t)6074000999ULL;
    while (lo < hi) {
        idx_t mid = lo + (hi - lo) / 2;
        if (A129691_tri(mid) >= n) hi = mid;
        else lo = mid + 1;
    }
    idx_t r = lo;
    idx_t k = n - A129691_tri(r - 1);
    if (r % k != 0) return 0;
    return A129691_dinv(r / k);
}
