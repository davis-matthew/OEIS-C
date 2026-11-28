/*
 * A181813  a(n)=smallest integer that, upon multiplying any integer from 1 to
 *          n, produces a member of A025487.
 * https://oeis.org/A181813
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   if A003418(n) = Product p(i)^e(i), then a(n) = Product
 *            A002110(i-1)^e(i), where p(i) is the i-th prime
 * Range:     u8 n <= 6, u16 n <= 10, u32 n <= 16, u64 n <= 22, u128 n <= 22,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 22 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool a181813_isprime(uint64_t m) {
    if (m < 2) return false;
    if (m % 2 == 0) return m == 2;
    for (uint64_t d = 3; d * d <= m; d += 2)
        if (m % d == 0) return false;
    return true;
}

seq_t a(idx_t n) {
    seq_t result = 1;
    seq_t prim = 1; /* product of primes smaller than p */
    for (uint64_t p = 2; p <= n; p++) {
        if (!a181813_isprime(p)) continue;
        unsigned e = 0;
        uint64_t q = p;
        while (q <= n) {
            e++;
            if (q > n / p) break;
            q *= p;
        }
        for (unsigned k = 0; k < e; k++) result *= prim;
        prim *= (seq_t)p;
    }
    return result;
}
