/*
 * A286271  a(0)=1; thereafter a(n) = Sum_{k=2..n+1} A006206(k).
 * https://oeis.org/A286271
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0)=1; a(n) = Sum_{k=2..n+1} A006206(k), where A006206(m) =
 *            (1/m)*Sum_{d|m} mu(m/d)*Lucas(d)
 * Range:     u8 n <= 13, u16 n <= 26, u32 n <= 41, u64 n <= 41, u128 n <= 41,
 *            big any n
 * Validated: partial, pass, 42 terms through n = 41 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A286271_moebius(uint64_t n) {
    int mu = 1;
    uint64_t d = 2;
    if (n == 1) return 1;
    while (d * d <= n) {
        if (n % d == 0) {
            n /= d;
            if (n % d == 0) return 0;
            mu = -mu;
        } else {
            d++;
        }
    }
    if (n > 1) mu = -mu;
    return mu;
}

static seq_t A006206_a(idx_t n) {
    seq_t pos_q = 0, neg_q = 0;
    long long rsum = 0;
    seq_t q0, q1;
    uint64_t r0, r1;
    idx_t k;

    q0 = (seq_t)(2 / n);
    r0 = 2 % n;
    q1 = (seq_t)(1 / n);
    r1 = 1 % n;

    for (k = 1; k <= n; k++) {
        if (k >= 2) {
            seq_t q2 = q0 + q1;
            uint64_t r2 = r0 + r1;
            if (r2 >= n) {
                r2 -= n;
                q2 += 1;
            }
            q0 = q1;
            r0 = r1;
            q1 = q2;
            r1 = r2;
        }
        if (n % k == 0) {
            int mu = A286271_moebius(n / k);
            if (mu > 0) {
                pos_q += q1;
                rsum += (long long)r1;
            } else if (mu < 0) {
                neg_q += q1;
                rsum -= (long long)r1;
            }
        }
    }

    {
        seq_t res = pos_q - neg_q;
        long long t = rsum / (long long)n;
        if (t >= 0)
            res += (seq_t)(unsigned long long)t;
        else
            res -= (seq_t)(unsigned long long)(-t);
        return res;
    }
}

seq_t a(idx_t n) {
    seq_t s = 1;
    idx_t k;
    if (n == 0) return s;
    s = 0;
    for (k = 2; k <= n + 1; k++) {
        s += A006206_a(k);
    }
    return s;
}
