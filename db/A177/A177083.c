/*
 * A177083  A006093(k)-fold repetition of A001248(k), k=1,2,3,..
 * https://oeis.org/A177083
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = prime(k)^2 where k is the least index with sum_{j=1..k}
 *            (prime(j)-1) >= n; i.e. A001248(k) repeated A006093(k) times.
 *            Computed by a running sum over primes
 * Range:     u8 n <= 35, u16 n <= 35, u32 n <= 35, u64 n <= 35, u128 n <= 35,
 *            big any n
 * Validated: partial, pass, 35 terms through n = 35 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool a177083_isprime(uint64_t x)
{
    if (x < 2) return false;
    if (x < 4) return true;
    if (x % 2 == 0) return false;
    for (uint64_t i = 3; i * i <= x; i += 2)
        if (x % i == 0) return false;
    return true;
}

seq_t a(idx_t n)
{
    uint64_t target = (uint64_t)n;
    uint64_t sum = 0;
    uint64_t p = 2;
    for (;;) {
        sum += p - 1;
        if (sum >= target) break;
        p = (p == 2) ? 3 : p + 2;
        while (!a177083_isprime(p)) p += 2;
    }
    seq_t r = (seq_t)p;
    return r * r;
}
