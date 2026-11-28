/*
 * A171560  The product of the n-th run of identical consecutive values of
 *          A123387.
 * https://oeis.org/A171560
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = v^c, where v is the n-th value with c>0 primes p, T(v-1)
 *            <= p < T(v), T(k)=k(k+1)/2; v = A123387(prime) value
 * Range:     u8 n <= 7, u16 n <= 15, u32 n <= 34, u64 n <= 34, u128 n <= 34,
 *            big any n
 * Validated: partial, pass, 34 terms through n = 34 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A171560_isprime(uint64_t x)
{
    if (x < 2) return false;
    if (x % 2 == 0) return x == 2;
    for (uint64_t d = 3; d * d <= x; d += 2)
        if (x % d == 0) return false;
    return true;
}

seq_t a(idx_t n)
{
    idx_t found = 0;
    for (uint64_t v = 2;; v++) {
        uint64_t lo = (v - 1) * v / 2;
        uint64_t hi = v * (v + 1) / 2;
        unsigned c = 0;
        for (uint64_t p = lo; p < hi; p++)
            if (A171560_isprime(p)) c++;
        if (c == 0) continue;
        found++;
        if (found == n) {
            seq_t r = 1;
            for (unsigned i = 0; i < c; i++) r = r * (seq_t)v;
            return r;
        }
    }
}
