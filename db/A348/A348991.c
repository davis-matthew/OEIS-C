/*
 * A348991  a(n) = A333791(A276086(n)).
 * https://oeis.org/A348991
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base, look
 * Formula:   a(n) = A333791(A276086(n)); the primorial-base digits of n are
 *            the prime exponents of m = A276086(n), and A333791(m) =
 *            A332993(m) - A332994(m), the sum of the divisor chain that
 *            removes the smallest prime factor each step minus the sum of the
 *            chain that removes the largest. Each chain sum is buil...
 * Range:     u8 n <= 20, u16 n <= 86, u32 n <= 418, u64 n <= 2308,
 *            u128 n <= 11550, big any n
 * Validated: full, pass, 11551 terms through n = 11550 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

seq_t a(idx_t n)
{
    static const unsigned pr[20] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71};
    unsigned e[20];
    int k = 0;
    uint64_t r = (uint64_t)n;
    for (int i = 0; i < 20; ++i) e[i] = 0;
    while (r > 0 && k < 20) {
        e[k] = (unsigned)(r % pr[k]);
        r /= pr[k];
        ++k;
    }
    /* small chain: removing smallest primes first leaves suffix products */
    seq_t cur = 1, sum_small = 1;
    for (int i = k - 1; i >= 0; --i) {
        for (unsigned j = 0; j < e[i]; ++j) {
            cur *= (seq_t)pr[i];
            sum_small += cur;
        }
    }
    /* large chain: removing largest primes first leaves prefix products */
    cur = 1;
    seq_t sum_large = 1;
    for (int i = 0; i < k; ++i) {
        for (unsigned j = 0; j < e[i]; ++j) {
            cur *= (seq_t)pr[i];
            sum_large += cur;
        }
    }
    return sum_small - sum_large;
}
