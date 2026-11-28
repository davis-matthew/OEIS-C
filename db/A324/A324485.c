/*
 * A324485  a(n) = A324484(n)/n.
 * https://oeis.org/A324485
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (1/n) * Sum_{d|n} mu(n/d) * A001350(d)^2. Each A001350(d)
 *            = L is written as L = q*n + r, so that floor(L^2/n) = q*q*n +
 *            2*q*r + floor(r*r/n). This means the full square, which can be
 *            about n times larger than a(n), is never formed
 * Range:     u8 n <= 8, u16 n <= 14, u32 n <= 26, u64 n <= 50, u128 n <= 96,
 *            big any n
 * Validated: full, pass, 2000 terms through n = 2000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int a324485_mu(idx_t m) {
    int r = 1;
    for (idx_t p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            m /= p;
            if (m % p == 0) return 0;
            r = -r;
        }
    }
    if (m > 1) r = -r;
    return r;
}

static seq_t a324485_A001350(idx_t n) {
    if (n == 0) return (seq_t)0;
    seq_t prev = (seq_t)2, cur = (seq_t)1;
    for (idx_t i = 1; i < n; i++) {
        seq_t nx = cur + prev;
        prev = cur;
        cur = nx;
    }
    if (n % 2 == 0) return cur - 2;
    return cur;
}

seq_t a(idx_t n) {
    seq_t pos = (seq_t)0, neg = (seq_t)0;
    long long rsum = 0;
    long long nn = (long long)n;
    for (idx_t d = 1; d <= n; d++) {
        if (n % d != 0) continue;
        int m = a324485_mu(n / d);
        if (m == 0) continue;
        seq_t L = a324485_A001350(d);
        seq_t q = L / (seq_t)n;
        long long r = (long long)(L % (seq_t)n);
        long long rr = r * r;
        seq_t quo = q * q * (seq_t)n + q * (seq_t)2 * (seq_t)r + (seq_t)(rr / nn);
        long long rem = rr % nn;
        if (m > 0) { pos += quo; rsum += rem; }
        else       { neg += quo; rsum -= rem; }
    }
    /* rsum is divisible by n since the total is an integer */
    if (rsum >= 0) pos += (seq_t)(rsum / nn);
    else           neg += (seq_t)((-rsum) / nn);
    return pos - neg;
}
