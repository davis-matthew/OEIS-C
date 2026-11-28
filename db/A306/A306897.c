/*
 * A306897  a(n) = A306896(n)/6.
 * https://oeis.org/A306897
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A306896(n)/6 = (1/3) * Sum_{d|n} (2^(d-1) + (-1)^d) *
 *            phi(n/d)
 * Range:     u8 n <= 10, u16 n <= 18, u32 n <= 34, u64 n <= 66, u128 n <= 130,
 *            big any n
 * Validated: full, pass, 3324 terms through n = 3324 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

/* Each term h(d) = 2^(d-1) + (-1)^d is split as 3*q + r (0 <= r < 3), computed */
/* without forming 2^(d-1), so no intermediate value exceeds a(n).            */
#include <stdint.h>
#include <stdbool.h>

static uint64_t A306897_phi(uint64_t n)
{
    uint64_t res = n, tmp = n;
    for (uint64_t p = 2; p * p <= tmp; ++p) {
        if (tmp % p == 0) {
            res -= res / p;
            while (tmp % p == 0) tmp /= p;
        }
    }
    if (tmp > 1) res -= res / tmp;
    return res;
}

/* For d >= 1: h(d) = 2^(d-1) + (-1)^d = 3*q + r; returns q, stores r. */
static seq_t A306897_split(idx_t d, unsigned *r_out)
{
    idx_t m = d - 1;
    seq_t f = (seq_t)0;      /* floor(2^i / 3) */
    unsigned rho = 1;        /* 2^i mod 3 */
    for (idx_t i = 0; i < m; ++i) {
        rho *= 2;
        f = f * 2 + (seq_t)(rho / 3);
        rho %= 3;
    }
    /* h = 3f + rho + s, s = +1 (d even) or -1 (d odd) */
    unsigned t = (d & 1) ? (rho - 1) : (rho + 1);   /* in 0..3 */
    seq_t q = f;
    if (t == 3) { q += 1; t = 0; }
    *r_out = t;
    return q;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    seq_t Q = (seq_t)0;
    uint64_t R = 0;
    for (idx_t i = 1; i * i <= n; ++i) {
        if (n % i == 0) {
            idx_t d1 = i, d2 = n / i;
            unsigned r;
            uint64_t ph;
            seq_t q;

            ph = A306897_phi(d2);
            q = A306897_split(d1, &r);
            Q += q * (seq_t)ph;
            R += (uint64_t)r * ph;

            if (d1 != d2) {
                ph = A306897_phi(d1);
                q = A306897_split(d2, &r);
                Q += q * (seq_t)ph;
                R += (uint64_t)r * ph;
            }
        }
    }
    return Q + (seq_t)(R / 3);
}
