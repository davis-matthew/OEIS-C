/*
 * A216639  A027642(6*n+6)/(sequence of period 2:repeat 42,210).
 * https://oeis.org/A216639
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A027642(6*n+6)/(42*A010686(n)) = product of primes p > 7
 *            with (p-1) | (6*n+6) (von Staudt-Clausen)
 * Range:     u8 n <= 3, u16 n <= 8, u32 n <= 28, u64 n <= 138, u128 n <= 838,
 *            big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_prime.h"

static void a216639_take(uint64_t d, seq_t *prod)
{
    uint64_t p = d + 1;
    if (p == 2 || p == 3 || p == 5 || p == 7) return;
    if (is_prime((idx_t)p)) *prod = *prod * (seq_t)p;
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n * 6 + 6;
    seq_t prod = (seq_t)1;
    for (uint64_t i = 1; i * i <= m; ++i) {
        if (m % i == 0) {
            a216639_take(i, &prod);
            uint64_t j = m / i;
            if (j != i) a216639_take(j, &prod);
        }
    }
    return prod;
}
