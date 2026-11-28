/*
 * A110254  Square-indexed values of A110243.
 * https://oeis.org/A110254
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = A110243(n^2) = #{odd m <= 2n^2+1 : gcd(m,n)=1} (n>0),
 *            a(0)=1; computed by inclusion-exclusion over the odd primes of n
 * Range:     u8 n <= 11, u16 n <= 48, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 48 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0) return 1;
    uint64_t pr[24];
    int k = 0;
    idx_t m = n;
    while ((m & 1) == 0) m >>= 1;
    for (idx_t p = 3; p <= m / p; p += 2) {
        if (m % p == 0) {
            pr[k++] = (uint64_t)p;
            while (m % p == 0) m /= p;
        }
    }
    if (m > 1) pr[k++] = (uint64_t)m;

    seq_t L = (seq_t)2 * (seq_t)n * (seq_t)n + 1;
    seq_t pos = 0, neg = 0;
    for (unsigned long mask = 0; mask < (1UL << k); mask++) {
        seq_t d = 1;
        int bits = 0;
        for (int i = 0; i < k; i++) {
            if (mask & (1UL << i)) {
                d *= (seq_t)pr[i];
                bits++;
            }
        }
        seq_t c = (L / d + 1) / 2;
        if (bits & 1) neg += c; else pos += c;
    }
    return pos - neg;
}
