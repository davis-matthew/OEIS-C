/*
 * A140581  Triangle read by rows: T(n,k) = A140254(n/k) if k divides n,
 *          T(n,k) = 0 otherwise.
 * https://oeis.org/A140581
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  tabl, sign
 * Formula:   T(n,k) = A140254(n/k) if k divides n, else 0; A140254(m) =
 *            Sum_{d|m} mu(d)*b(m/d), b(j) = p if j is a power of prime p,
 *            else 1 (b(1)=1). Triangle read by rows
 * Range:     i8 n <= 1275, i16 n <= 1275, i32 n <= 1275, i64 n <= 1275,
 *            i128 n <= 1275, big any n
 * Validated: full, pass, 1275 terms through n = 1275 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A140254_ppb(idx_t x)
{
    if (x == 1) return (seq_t)1;
    idx_t p = 0;
    if (x % 2 == 0) p = 2;
    else {
        for (idx_t q = 3; q * q <= x; q += 2) {
            if (x % q == 0) { p = q; break; }
        }
        if (p == 0) return (seq_t)x;  /* x is prime */
    }
    while (x % p == 0) x /= p;
    if (x == 1) return (seq_t)p;
    return (seq_t)1;
}

static seq_t A140254_a(idx_t n)
{
    idx_t pr[24];
    int cnt = 0;
    idx_t t = n;
    if (t % 2 == 0) {
        pr[cnt++] = 2;
        while (t % 2 == 0) t /= 2;
    }
    for (idx_t p = 3; p * p <= t; p += 2) {
        if (t % p == 0) {
            pr[cnt++] = p;
            while (t % p == 0) t /= p;
        }
    }
    if (t > 1) pr[cnt++] = t;

    seq_t sum = 0;
    for (unsigned mask = 0; mask < (1u << cnt); mask++) {
        idx_t d = 1;
        int sgn = 1;
        for (int i = 0; i < cnt; i++) {
            if (mask & (1u << i)) { d *= pr[i]; sgn = -sgn; }
        }
        seq_t b = A140254_ppb(n / d);
        if (sgn > 0) sum += b; else sum -= b;
    }
    return sum;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    idx_t r = 1;
    while (r * (r + 1) / 2 < n) ++r;
    idx_t c = n - r * (r - 1) / 2;
    if (r % c != 0) return 0;
    return A140254_a(r / c);
}
