/*
 * A386573  Sum of the squarefree balanced divisors of n.
 * https://oeis.org/A386573
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{d|n} d * c(d) * mu(d)^2, c(d) = 1 if phi(d) divides
 *            sigma(d) else 0 (A351114); sum over squarefree divisors d via
 *            subsets of distinct primes
 * Range:     u8 n <= 100, u16 n <= 100, u32 n <= 100, u64 n <= 100,
 *            u128 n <= 100, big any n
 * Validated: partial, pass, 100 terms through n = 100 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    idx_t primes[20];
    int k = 0;
    idx_t t = n;
    for (idx_t p = 2; p <= t / p; ++p) {
        if (t % p != 0) continue;
        primes[k++] = p;
        while (t % p == 0) t /= p;
    }
    if (t > 1) primes[k++] = t;

    seq_t total = 0;
    for (uint32_t mask = 0; mask < ((uint32_t)1 << k); ++mask) {
        seq_t d = 1, ph = 1, sg = 1;
        for (int i = 0; i < k; ++i) {
            if (mask & ((uint32_t)1 << i)) {
                d = d * (seq_t)primes[i];
                ph = ph * (seq_t)(primes[i] - 1);
                sg = sg * (seq_t)(primes[i] + 1);
            }
        }
        if (sg % ph == 0) total += d;
    }
    return total;
}
