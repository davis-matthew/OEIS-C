/*
 * A324489  a(n) = A324488(n)/n.
 * https://oeis.org/A324489
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (1/n) * Sum_{d|n} mu(n/d) * A001350(d)^3, A001350(d) =
 *            Lucas(d) - 1 - (-1)^d. Each A001350(d)^3 is split into its
 *            quotient and remainder by n before summing, so no intermediate
 *            value is much larger than a(n)
 * Range:     u8 n <= 4, u16 n <= 9, u32 n <= 17, u64 n <= 33, u128 n <= 64,
 *            big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static int A324489_mu(idx_t m) {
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

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)0;
    seq_t N = (seq_t)n;
    seq_t Q = 0;          /* sum of mu * floor(v^3 / n), modular wrap is fine */
    long long R = 0;      /* sum of mu * (v^3 mod n) */
    seq_t prev = 2, cur = 1; /* Lucas(0), Lucas(1) */
    for (idx_t i = 1; i <= n; i++) {
        if (i > 1) {
            seq_t nx = cur + prev;
            prev = cur;
            cur = nx;
        }
        if (n % i == 0) {
            int m = A324489_mu(n / i);
            if (m == 0) continue;
            seq_t v = (i % 2 == 0) ? (cur - 2) : cur;
            seq_t v2 = v * v;
            seq_t q1 = v2 / N;
            seq_t r1 = v2 % N;
            seq_t t = v * r1;
            seq_t q = v * q1 + t / N;
            long long r = (long long)(t % N);
            if (m > 0) { Q += q; R += r; }
            else       { Q -= q; R -= r; }
        }
    }
    /* R is divisible by n, since the whole sum is */
    long long adj = R / (long long)n;
    if (adj >= 0) Q += (seq_t)adj;
    else Q -= (seq_t)(-adj);
    return Q;
}
