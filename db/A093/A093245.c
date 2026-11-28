/*
 * A093245  a(n) is the lesser term of the smallest twin prime pair such that
 *          if P=(a(n)^2+n)^2+n, then P and P+2 are also twin primes. a(n) is
 *          0 if no such pair exists.
 * https://oeis.org/A093245
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   least twin-prime lesser member p with P = (p^2+n)^2+n and P+2 both prime;
 *            0 when 3 | n (P or P+2 is then divisible by 3)
 * Range:     u8 n <= 3, u16 n <= 75, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-25)
 * Helpers:   factor_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/factor_u128.h"

/* P is formed in 128 bits; the search over twin primes is unbounded */
seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    if (N % 3 == 0) return 0;
    for (uint64_t p = 3;; p += 2) {
        if (!fu128_isprime(p) || !fu128_isprime(p + 2)) continue;
        fu128 t = (fu128)p * p + N, P = t * t + N;
        if (fu128_isprime(P) && fu128_isprime(P + 2)) return (seq_t)p;
    }
}
