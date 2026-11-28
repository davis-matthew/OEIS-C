/*
 * A336305  Alternating row sums of triangle A211343.
 * https://oeis.org/A336305
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (sigma(n) + A067742(n))/2, where A067742(n) is the number
 *            of divisors d of n with n/2 <= d^2 < 2n (conjectured in the OEIS
 *            entry; checked against the listed terms)
 * Range:     u8 n <= 73, u16 n <= 73, u32 n <= 73, u64 n <= 73, u128 n <= 73,
 *            big any n
 * Validated: partial, pass, 73 terms through n = 73 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A336305_sigma(uint64_t m)
{
    seq_t result = 1;
    uint64_t p;
    for (p = 2; p * p <= m; p += (p == 2 ? 1 : 2)) {
        if (m % p == 0) {
            seq_t term = 1;
            seq_t pw = 1;
            while (m % p == 0) {
                m /= p;
                pw *= (seq_t)p;
                term += pw;
            }
            result *= term;
        }
    }
    if (m > 1) {
        result *= ((seq_t)m + 1);
    }
    return result;
}

static seq_t A336305_mid(uint64_t n)
{
    seq_t cnt = 0;
    seq_t two_n = (seq_t)2 * (seq_t)n;
    seq_t n_half = ((seq_t)n + 1) / 2; /* ceil(n/2) */
    uint64_t d;
    for (d = 1; ; ++d) {
        seq_t sq = (seq_t)d * (seq_t)d;
        if (sq >= two_n) break;
        if (sq >= n_half && n % d == 0) cnt++;
    }
    return cnt;
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    return (A336305_sigma(m) + A336305_mid(m)) / 2;
}
