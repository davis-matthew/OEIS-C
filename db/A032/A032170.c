/*
 * A032170  "CHK" (necklace, identity, unlabeled) transform of 1, 2, 3, 4, ...
 * https://oeis.org/A032170
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (1/n)*Sum_{d | n} mu(n/d)*A004146(d), where A004146(d) =
 *            L(2*d) - 2, L(2*k) = 3*L(2*k-2) - L(2*k-4), L(0) = 2, L(2) = 3;
 *            for n > 1 the -2 terms cancel, so a(n) = (1/n)*Sum_{d | n}
 *            mu(n/d)*L(2*d). Each L(2*k) is tracked as q*n + r
 * Range:     u8 n <= 7, u16 n <= 14, u32 n <= 26, u64 n <= 50, u128 n <= 96,
 *            big any n
 * Validated: full, pass, 2400 terms through n = 2400 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static int A032170_mu(idx_t m) {
    int res = 1;
    idx_t p;
    if (m == 1) return 1;
    for (p = 2; p <= m / p; p++) {
        if (m % p == 0) {
            m /= p;
            if (m % p == 0) return 0;
            res = -res;
        }
    }
    if (m > 1) res = -res;
    return res;
}

seq_t a(idx_t n) {
    if (n == 1) return (seq_t)1;

    long long nn = (long long)n;
    /* L(2k-4) and L(2k-2) written as q*n + r with 0 <= r < n */
    seq_t q2 = (seq_t)(2 / n), q1 = (seq_t)(3 / n);
    long long r2 = 2 % nn, r1 = 3 % nn;

    seq_t pos = 0, neg = 0;
    long long rsum = 0;

    /* d = 1 corresponds to L(2) */
    {
        int mu = A032170_mu(n);
        if (mu == 1) { pos += q1; rsum += r1; }
        else if (mu == -1) { neg += q1; rsum -= r1; }
    }

    for (idx_t k = 2; k <= n; k++) {
        long long v = 3 * r1 - r2;
        long long c;
        if (v >= 0) c = v / nn;
        else c = -((-v + nn - 1) / nn);
        long long r = v - c * nn;
        /* q = 3*q1 - q2 + c, with c in [-1, 2]; keep intermediates nonnegative */
        seq_t q = (seq_t)3 * q1 + (seq_t)(c + 1);
        q -= q2;
        q -= (seq_t)1;

        q2 = q1; r2 = r1;
        q1 = q;  r1 = r;

        if (n % k == 0) {
            int mu = A032170_mu(n / k);
            if (mu == 1) { pos += q; rsum += r; }
            else if (mu == -1) { neg += q; rsum -= r; }
        }
    }

    long long t = rsum / nn; /* exact: the total sum is divisible by n */
    seq_t res;
    if (t >= 0) {
        res = pos + (seq_t)t;
        res -= neg;
    } else {
        res = pos - neg;
        res -= (seq_t)(-t);
    }
    return res;
}
