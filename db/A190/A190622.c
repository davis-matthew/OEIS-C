/*
 * A190622  Omit the initial 1 from A000141 and take the Mobius transform.
 * https://oeis.org/A190622
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{d|n} mu(n/d)*b(d), where b(k) = A000141(k) for k >=
 *            1 (A000141 with its initial 1 omitted)
 * Range:     u8 n <= 4, u16 n <= 50, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 50 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static void A000141_add_div(idx_t n, idx_t d, seq_t *pos, seq_t *neg)
{
    seq_t sq = (seq_t)d * (seq_t)d;
    idx_t q = n / d;
    if (d % 4 == 3) *pos += 4 * sq;
    else if (d % 4 == 1) *neg += 4 * sq;
    if (q % 4 == 1) *pos += 16 * sq;
    else if (q % 4 == 3) *neg += 16 * sq;
}

static seq_t A000141_a(idx_t n)
{
    seq_t pos = 0, neg = 0;
    idx_t d;
    if (n == 0) return (seq_t)1;
    for (d = 1; d * d <= n; d++) {
        if (n % d == 0) {
            A000141_add_div(n, d, &pos, &neg);
            if (d != n / d) A000141_add_div(n, n / d, &pos, &neg);
        }
    }
    return pos - neg;
}

/* SHARED_HELPER: Moebius function by trial division, returns -1, 0 or 1 */
static int a190622_mu(idx_t m)
{
    int r = 1;
    idx_t p;
    for (p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            m /= p;
            if (m % p == 0) return 0;
            r = -r;
        }
    }
    if (m > 1) r = -r;
    return r;
}

seq_t a(idx_t n)
{
    seq_t pos = 0, neg = 0;
    idx_t d;
    for (d = 1; d * d <= n; d++) {
        if (n % d == 0) {
            idx_t e = n / d;
            int m = a190622_mu(e);
            if (m > 0) pos += A000141_a(d);
            else if (m < 0) neg += A000141_a(d);
            if (e != d) {
                m = a190622_mu(d);
                if (m > 0) pos += A000141_a(e);
                else if (m < 0) neg += A000141_a(e);
            }
        }
    }
    return pos - neg;
}
