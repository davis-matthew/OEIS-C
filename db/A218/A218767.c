/*
 * A218767  Total number of divisors and anti-divisors of n.
 * https://oeis.org/A218767
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = tau(n) + antitau(n), with antitau(1)=0 and, for n >= 2,
 *            antitau(n) = tau(2n-1) + tau(2n+1) + tau(oddpart(n)) - 5
 * Range:     u8 n <= 86, u16 n <= 86, u32 n <= 86, u64 n <= 86, u128 n <= 86,
 *            big any n
 * Validated: partial, pass, 86 terms through n = 86 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A218767_tau(idx_t m)
{
    seq_t result = 1;
    idx_t p;
    if (m == 0)
        return (seq_t)0;
    for (p = 2; p <= m / p; p++) {
        if (m % p == 0) {
            unsigned e = 0;
            while (m % p == 0) {
                m /= p;
                e++;
            }
            result *= (seq_t)(e + 1);
        }
    }
    if (m > 1)
        result *= 2;
    return result;
}

seq_t a(idx_t n)
{
    seq_t t = A218767_tau(n);
    if (n <= 1)
        return t;
    idx_t odd = n;
    while ((odd & 1) == 0)
        odd >>= 1;
    seq_t anti = A218767_tau(2 * n - 1) + A218767_tau(2 * n + 1) + A218767_tau(odd);
    anti -= 5;
    return t + anti;
}
