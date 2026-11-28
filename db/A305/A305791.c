/*
 * A305791  Dirichlet convolution of A175851 with itself.
 * https://oeis.org/A305791
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{d|n} A175851(d)*A175851(n/d), where A175851(m) = 1
 *            for noncomposite m, else m - previousprime(m) + 1
 * Range:     u8 n <= 755, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_prime.h"

static seq_t A175851_a(idx_t m)
{
    if (m <= 3) return 1;
    if (is_prime(m)) return 1;
    idx_t p = m - 1;
    while (p >= 2 && !is_prime(p)) --p;
    return (seq_t)(m - p + 1);
}

seq_t a(idx_t n)
{
    seq_t s = 0;
    for (idx_t d = 1; d <= n / d; ++d) {
        if (n % d == 0) {
            idx_t e = n / d;
            seq_t t = A175851_a(d) * A175851_a(e);
            if (d != e) t = t * 2;
            s += t;
        }
    }
    return s;
}
