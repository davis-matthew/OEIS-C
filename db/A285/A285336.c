/*
 * A285336  a(n) = numerator of A065642(n)/n.
 * https://oeis.org/A285336
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, frac
 * Formula:   a(n) = A065642(n)/gcd(A065642(n), n), where A065642(n) is found
 *            by search: the least multiple m of rad(n) with m > n and the
 *            same prime set as n; a(1) = 1
 * Range:     u8 n <= 16, u16 n <= 256, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t A285336_gcd(seq_t x, seq_t y)
{
    while (y != 0) {
        seq_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

seq_t a(idx_t n)
{
    if (n <= 1) return 1;

    idx_t pr[24];
    int cnt = 0;
    idx_t m = n;
    for (idx_t p = 2; p * p <= m; ++p) {
        if (m % p == 0) {
            pr[cnt++] = p;
            while (m % p == 0) m /= p;
        }
    }
    if (m > 1) pr[cnt++] = m;

    seq_t rad = 1;
    for (int i = 0; i < cnt; ++i) rad *= (seq_t)pr[i];

    seq_t sn = (seq_t)n;
    seq_t cand = (sn / rad + 1) * rad;
    for (;; cand += rad) {
        seq_t t = cand;
        for (int i = 0; i < cnt; ++i) {
            seq_t p = (seq_t)pr[i];
            while (t % p == 0) t /= p;
        }
        if (t == 1) break;
    }
    seq_t g = A285336_gcd(cand, sn);
    return cand / g;
}
