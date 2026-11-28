/*
 * A325965  a(n) is the least k >= A020639(n) such that n-k and n-(sigma(n)-k)
 *          are relatively prime.
 * https://oeis.org/A325965
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k >= A020639(n) with gcd(n-k, n-(sigma(n)-k)) = 1
 *            (search over k; gcd(0,m)=m)
 * Range:     u8 n <= 107, u16 n <= 17639, u32 n <= 20000, u64 n <= 20000,
 *            u128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t A325965_sigma(idx_t n)
{
    seq_t result = 1;
    uint64_t m = (uint64_t)n;
    uint64_t p;
    for (p = 2; p * p <= m; p += (p == 2 ? 1 : 2)) {
        if (m % p == 0) {
            seq_t term = 1, pw = 1;
            while (m % p == 0) {
                m /= p;
                pw *= (seq_t)p;
                term += pw;
            }
            result *= term;
        }
    }
    if (m > 1) result *= ((seq_t)m + 1);
    return result;
}

static idx_t A325965_lpf(idx_t n)
{
    idx_t i;
    if (n <= 1) return 1;
    if (n % 2 == 0) return 2;
    for (i = 3; i <= n / i; i += 2)
        if (n % i == 0) return i;
    return n;
}

static seq_t A325965_gcd(seq_t x, seq_t y)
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
    seq_t N = (seq_t)n;
    seq_t s = A325965_sigma(n);
    seq_t k;
    for (k = (seq_t)A325965_lpf(n); ; k++) {
        seq_t x = (k >= N) ? (k - N) : (N - k);
        seq_t y = (N + k >= s) ? (N + k - s) : (s - N - k);
        if (A325965_gcd(x, y) == 1) return k;
    }
}
