/*
 * A054080  Inverse Moebius transform of A001037 (starting at term 0).
 * https://oeis.org/A054080
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{d | n+1} A001037(d-1), where A001037(k) =
 *            (1/k)*Sum_{e | k} mu(k/e)*2^e for k >= 1, A001037(0) = 1
 * Range:     u8 n <= 11, u16 n <= 20, u32 n <= 34, u64 n <= 34, u128 n <= 34,
 *            big any n
 * Validated: partial, pass, 35 terms through n = 34 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A001037_mu(uint64_t m) {
    int r = 1;
    for (uint64_t p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            m /= p;
            if (m % p == 0) return 0;
            r = -r;
        }
    }
    if (m > 1) r = -r;
    return r;
}

static seq_t A001037_qdiv(idx_t d, uint64_t n, uint64_t *rem) {
    seq_t q = 0;
    uint64_t r = 0;
    for (idx_t i = 0; i <= d; i++) {
        r = 2 * r + (i == 0 ? 1 : 0);
        q = q + q;
        if (r >= n) {
            r -= n;
            q = q + 1;
        }
    }
    *rem = r;
    return q;
}

static seq_t A001037_a(idx_t n) {
    if (n == 0) return 1;
    seq_t pos = 0, neg = 0;
    long long R = 0;
    for (idx_t d = 1; d <= n; d++) {
        if (n % d != 0) continue;
        int mu = A001037_mu(n / d);
        if (mu == 0) continue;
        uint64_t r;
        seq_t q = A001037_qdiv(d, n, &r);
        if (mu > 0) {
            pos = pos + q;
            R += (long long)r;
        } else {
            neg = neg + q;
            R -= (long long)r;
        }
    }
    seq_t res = pos - neg;
    long long c = R / (long long)n;
    if (c >= 0) res = res + (seq_t)(unsigned long long)c;
    else res = res - (seq_t)(unsigned long long)(-c);
    return res;
}

seq_t a(idx_t n) {
    idx_t m = n + 1;
    seq_t s = 0;
    for (idx_t d = 1; d <= m; d++) {
        if (m % d != 0) continue;
        s = s + A001037_a(d - 1);
    }
    return s;
}
