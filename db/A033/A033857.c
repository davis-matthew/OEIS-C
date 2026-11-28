/*
 * A033857  Numbers k such that j(k)*phi(k) = usigma(k), where j(k) =
 *          A033831(k), and usigma(k) = sum of unitary divisors of k
 *          (A034448).
 * https://oeis.org/A033857
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = n-th k such that A033831(k)*phi(k) = A034448(k); found by
 *            a direct search over k (no terms are known beyond a(7) = 1254,
 *            so the search is capped)
 * Range:     u8 n <= 5, u16 n <= 7, u32 n <= 7, u64 n <= 7, u128 n <= 7,
 *            big any n
 * Validated: partial, pass, 7 terms through n = 7 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

static uint64_t A033857_j(uint64_t k)
{
    uint64_t cnt = 0, i;
    for (i = 1; i * i <= k; ++i) {
        if (k % i == 0) {
            uint64_t d = k / i;
            if (d >= 3 && i + 2 <= d)
                ++cnt;
        }
    }
    return cnt;
}

static int A033857_test(uint64_t k)
{
    uint64_t m = k, phi = 1, us = 1, p;
    for (p = 2; p * p <= m; ++p) {
        if (m % p == 0) {
            uint64_t pe = 1, ph = 1;
            while (m % p == 0) {
                m /= p;
                ph = pe;
                pe *= p;
            }
            phi *= ph * (p - 1);
            us *= pe + 1;
        }
    }
    if (m > 1) {
        phi *= (m - 1);
        us *= (m + 1);
    }
    return A033857_j(k) * phi == us;
}

seq_t a(idx_t n)
{
    static uint64_t found[64];
    static size_t nfound = 0;
    static uint64_t next_k = 1;
    const uint64_t LIMIT = 2000000;

    while (nfound < (size_t)n && nfound < 64 && next_k <= LIMIT) {
        if (A033857_test(next_k))
            found[nfound++] = next_k;
        ++next_k;
    }
    if (n >= 1 && (size_t)n <= nfound)
        return (seq_t)found[n - 1];
    return (seq_t)0;
}
